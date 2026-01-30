# Langgraph

## langgraph tool nodes

- a tool node is basically a python function
- the docstring of a node plays a significant role, especially when the node is a tool used by an LLM agent. The LLM uses the docstring to understand the function's purpose, validate input/output types, and decide when and how to use the tool, directly impacting the tool selection mechanism and overall accuracy of the agent's decisions. In particular, see documentation of [tool](https://python.langchain.com/api_reference/core/tools/langchain_core.tools.convert.tool.html):

`langchain_core.tools.convert.tool`

* description:

Optional description for the tool. Precedence for the tool description value is as follows:

- description argument (used even if docstring and/or args_schema are provided)
- tool function docstring (used even if args_schema is provided)
- args_schema description (used only if description / docstring are not provided)

