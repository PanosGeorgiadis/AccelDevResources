## Opinions

### Agile / Scrum

 • Benefits: Rapid feedback loops, continuous testing, higher adaptability to change.
 • Pitfalls: If sprint goals shift too often, quality can suffer; PMs risk backlog chaos.

### (from a LinkedIn post)

1.  The Scrum Master is a servant leader, not a manager.
2.  The Product Owner sets the vision; the team decides how to get there.
3.  Daily Stand-ups are for alignment, not status updates.
4.  A Sprint is a commitment to a goal, not a checklist of tasks.
5.  Clear user stories lead to better understanding and results.
6.  Velocity is a tool, not the goal; focus on value delivered.
7.  Embrace change; it’s part of iterative improvement.
8.  Retrospectives are for action, not blame.
9.  A well-maintained backlog drives productive sprints.
10. Sprint Reviews are about feedback, not presentations.
11. Cross-functional teams build better solutions.
12. Definition of “Done” must be clear and agreed upon.
13. Planning is collaborative; everyone contributes.
14. Limit Work in Progress (WIP) to prevent bottlenecks.
15. Transparency is essential for effective Scrum.
16. Refinement is continuous; don’t wait until the last minute.
17. Adapt your process based on what the team needs.
18. Focus on outcomes, not just outputs.
19. Ensure tasks are broken down small enough to complete within a sprint.
20. Stakeholders’ input is valuable, but the team drives the work.
21. Scrum is a framework, not a set of strict rules; tailor it as needed.


### Kanban

 • Benefits: Visual workflow, clear bottleneck detection, steady flow supports QA.
 • Pitfalls: Without discipline, priorities blur and testing coverage can lag.

### Waterfall

 • Benefits: Clear requirements up front, predictable delivery, structured QA phases.
 • Pitfalls: Late testing cycles mean defects are costly; little room for PM course correction.

### Scaled Frameworks (SAFe, LeSS, etc.)

 • Benefits: Alignment across large orgs, synchronized delivery, QA standardization.
 • Pitfalls: Heavy overhead, slower responsiveness, PMs can drown in process.

The key insight: No methodology guarantees quality or product success on its own.

The winning formula comes from how teams adapt the methodology to balance speed, clarity, and quality at scale.

![software process](sw_processes.jpg)


## The Joel Test

    Do you use source control?
    Can you make a build in one step?
    Do you make daily builds?
    Do you have a bug database?
    Do you fix bugs before writing new code?
    Do you have an up-to-date schedule?
    Do you have a spec?
    Do programmers have quiet working conditions?
    Do you use the best tools money can buy?
    Do you have testers?
    Do new candidates write code during their interview?
    Do you do hallway usability testing? (= guerilla testing)

## Requirements management

### Product/feature development complexity

Product development complexity is often assessed using a _value vs. complexity matrix_, where one axis represents the "Business Value" of a feature or initiative and the other axis represents its "Complexity/Effort" to develop. This visual tool helps teams prioritize initiatives by plotting them on a 2x2 grid, categorizing them into quadrants like high-value/low-complexity (quick wins), high-value/high-complexity (major projects), low-value/low-complexity (fill-ins), and low-value/high-complexity (thankless tasks)

## Test-driven development (TDD)

* red-green-refactor cycle

Three distinct phases:

- writing a failing test (Red),
- writing the code to pass the test (Green),
- and improving the code without altering its functionality (Refactor).

## API-first development

"The API-first approach prioritizes APIs at the beginning of the software development process, positioning APIs as the building blocks of software". Design starts with the API, before any code is written.<br/>
Ideal for microservices architectures.