# This is a general application of an agent with tools that will keep using the tools until it can give a final answer
# Simplistic, but works for many scenarios

# Definitions of the LangChain Tools and LangGraph nodes

AGENT = "agent"
TOOLS = "tools"

# 'config' module should contain the LLM API_KEYs, llm instance (any foundation AI model such as Azure AI), and the prompts
import config

# 'vectorstore_retriever_tools': module creates a vector store  (e.g. FAISS) that contains the context where the agent draws information from; in essence it provides the retrieval-based tools for the agent which are formed from ingesting a source code repository as context
import vectorstore_retriever_tools
from langchain_core.messages import SystemMessage
from langgraph.graph import MessagesState
from langsmith import traceable

llm_with_tools = config.llm_openai.bind_tools(vectorstore_retriever_tools)

@traceable(run_type="llm", name="AI assistant")
def assistant(state: MessagesState):
    system_prompt = SystemMessage(content=config.system_prompt)
    return {
        "messages": [llm_with_tools.invoke([system_prompt] + state["messages"])],
        "recursion_limit": 100,
    }

# main.py : main application

import generate_mermaid # a module with a function that creates a mermaid diagram for the graph
from langchain_core.messages import HumanMessage
from langgraph.checkpoint.memory import MemorySaver
from langgraph.graph import END, START, MessagesState, StateGraph
from langgraph.prebuilt import ToolNode, tools_condition

LAST = -1
generate_graph_image = True

if __name__ == "__main__":

    workflow = StateGraph(MessagesState)

    # --- define the nodes ---
    workflow.add_node(AGENT, assistant)
    workflow.add_node(TOOLS, ToolNode(vectorstore_retriever_tools))

    # --- build graph ---
    workflow.add_edge(START, AGENT)
    workflow.add_conditional_edges(
        AGENT, tools_condition
    )  # NOTE: it seems that when using tool_condition the tool node must be named nothing else than "tools"!
    workflow.add_edge(TOOLS, AGENT)
    memory = MemorySaver()
    app = workflow.compile(checkpointer=memory)

    if generate_graph_image:
        generate_mermaid(app, "LangGraphModel.png")

    thread = {"configurable": {"thread_id": "1"}}
    while True:
        user_input = input(
            "Ask a question to your assistant (type 'quit' to exit): "
        )
        if user_input.lower() == "quit":
            break
        print("\nAnswering...")
        for event in app.stream(
            input={
                "messages": HumanMessage(content=user_input),
            },
            config=thread,
            stream_mode="values",
        ):
            event["messages"][LAST].pretty_print()
