# Mermaid Diagrams

*A beginner's guide to creating diagrams with text*

**Training context:** Documentation for software and embedded systems projects, including ESP32 development.

## 1. What is Mermaid?

Mermaid is a text-based diagramming tool. Instead of dragging boxes and arrows with a mouse, you write a few lines of text and a compatible editor turns those lines into a diagram.

Think of it like giving instructions to a robot: you tell it which boxes to create and which arrows should connect them. Mermaid follows those instructions and draws the diagram.

### Why use it?

- Diagrams can be stored as plain text in a `.md` Markdown file.
- They are easy to update when a process changes.
- They are useful for documenting program logic, workflows, system architecture, and communication between components.
- They can be reviewed through version control, just like source code.

You can experiment in the [Mermaid Live Editor](https://mermaid.live/). GitHub supports Mermaid diagrams in supported Markdown contexts. If a platform does not render Mermaid, the code may appear as plain text.

## 2. Your first Mermaid flowchart

A flowchart shows the steps in a process and the direction in which the process moves.

### Example: a simple LED program

```mermaid
flowchart TD
    A([Start]) --> B[Configure GPIO]
    B --> C[Turn LED ON]
    C --> D[Wait 1 second]
    D --> E[Turn LED OFF]
    E --> F([End])
```

**How to read it:**

- `flowchart TD` means a top-to-bottom flowchart.
- Each ID (`A`, `B`, `C`, etc.) identifies a node.
- Text inside brackets is what appears in the diagram.
- `-->` connects one step to the next.

## 3. Flowchart directions

| Direction | Meaning |
|---|---|
| `TD` or `TB` | Top to bottom |
| `BT` | Bottom to top |
| `LR` | Left to right |
| `RL` | Right to left |

Example:

```mermaid
flowchart LR
    A[Input] --> B[Process] --> C[Output]
```

## 4. Common flowchart shapes

The brackets around a node ID determine its shape. The ID is the internal name; the text inside the brackets is displayed in the diagram.

| Syntax | Typical meaning |
|---|---|
| `A[Process]` | Rectangle – a process or action |
| `A([Start])` | Rounded stadium – often used for start/end |
| `A{Condition?}` | Diamond – a decision |
| `A[(Database)]` | Database / cylinder-style node |
| `A((Point))` | Circle |
| `A[[Subroutine]]` | Subroutine / predefined process |

## 5. Decisions and branches

Use a diamond-shaped node for a question or condition. Label the arrows to show the possible answers.

```mermaid
flowchart TD
    A([Start]) --> B[Read temperature]
    B --> C{Temperature > 30 C?}
    C -->|Yes| D[Turn fan ON]
    C -->|No| E[Keep fan OFF]
    D --> F([End])
    E --> F
```

The syntax `-->|Yes|` puts a label on the arrow. The two branches represent different outcomes of the condition.

## 6. Connecting nodes and styling

### Common connectors

```text
A --> B    solid arrow
A --- B    line without arrow
A -.-> B   dotted arrow
A ==> B    thick arrow
```

### Give a node a style

```mermaid
flowchart TD
    A[Start] --> B[Important step]
    style B fill:#fff2cc,stroke:#d6b656,stroke-width:2px
```

Styling is optional. First make sure the diagram's logic and connections are correct; add colours only when they improve readability.

## 7. Grouping steps with subgraphs

A subgraph groups related nodes together. This is useful when documenting separate parts of a system.

```mermaid
flowchart LR
    subgraph Device
        A[ESP32] --> B[Read sensor]
    end
    subgraph Cloud
        C[MQTT Broker] --> D[Dashboard]
    end
    B --> C
```

## 8. A simple sequence diagram

A sequence diagram shows how different participants communicate over time. It is useful for showing messages between an ESP32, an MQTT broker, and a dashboard.

```mermaid
sequenceDiagram
    participant E as ESP32
    participant M as MQTT Broker
    participant D as Dashboard
    E->>M: Publish sensor data
    M-->>D: Forward message
    D->>M: Send LED command
    M-->>E: Deliver command
    E->>E: Change GPIO state
```

- **Participants** are declared with `participant`.
- A message arrow such as `->>` shows communication.
- The order from top to bottom represents the passage of time.

## 9. How to add Mermaid to a Markdown file

In a Markdown file, place Mermaid code inside a fenced code block labelled `mermaid`:

````markdown
```mermaid
flowchart TD
    A([Start]) --> B[Run ESP32]
    B --> C[Read sensor]
    C --> D[Publish MQTT data]
    D --> E([End])
```
````

**Important:** The opening fence must say `mermaid`. A normal code fence without that label will usually display the code as text instead of rendering a diagram.

## 10. Practical exercises

1. Create a flowchart for turning an LED ON and OFF.
2. Create a decision flowchart: if Wi-Fi connects, publish data; otherwise, retry connection.
3. Create a sequence diagram showing ESP32 → MQTT broker → dashboard.
4. Save the diagrams in `02-Documentation/mermaid-guide.md` in your GitHub repository.

## 11. Common mistakes

- Forgetting the diagram type line, such as `flowchart TD`.
- Using a node ID inconsistently or accidentally reusing an ID for a different step.
- Forgetting to close a Markdown code fence with three backticks.
- Making a diagram too large. Split complex systems into smaller diagrams.
- Assuming every Markdown viewer supports Mermaid rendering.

## 12. Quick knowledge check

1. Which line starts a top-to-bottom flowchart?
2. Which shape is commonly used for a decision?
3. What does `A --> B` mean?
4. Which Markdown code fence label is used to render Mermaid?

**Answers:** 1. `flowchart TD`. 2. Diamond, written as `A{Condition}`. 3. A directed connection from A to B. 4. `mermaid`.

## Useful references

- [Mermaid documentation](https://mermaid.js.org/intro/)
- [Mermaid Live Editor](https://mermaid.live/)
- [GitHub documentation for creating diagrams](https://docs.github.com/en/get-started/writing-on-github/working-with-advanced-formatting/creating-diagrams)
