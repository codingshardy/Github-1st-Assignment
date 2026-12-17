# Markdown Language

*A beginner-friendly guide to syntax, formatting and practical usage*

**Training context:** Documentation for software and embedded systems projects, including ESP32 development.

## 1. What is Markdown?

Markdown is a lightweight markup language. It lets you format plain text using a small set of easy-to-read symbols. You write the text and its formatting instructions together; a Markdown viewer (such as GitHub) renders it as a formatted page.

Think of it this way: plain text is the information you want to communicate. Markdown symbols are simple instructions telling the viewer which parts are headings, bold text, lists, links, tables or code.

## 2. Why is Markdown used?

Markdown is popular because it is simple to write, readable even before rendering, portable between many tools, and well suited to technical documentation.

| Benefit | What it means |
|---|---|
| Easy to learn | A few symbols create most common formatting. |
| Readable source | The raw `.md` file is still understandable as plain text. |
| Portable | Supported by GitHub and many editors and documentation tools. |
| Useful for developers | Good for README files, guides, notes, changelogs and instructions. |

## 3. Markdown file extension

Markdown files commonly use the `.md` extension. For example, `README.md` is a Markdown file that GitHub can display on a repository page. You can edit it in VS Code or another text editor.

## 4. Common Markdown syntax

### 4.1 Headings

Use one to six hash symbols (`#`). More hash symbols mean a lower-level, smaller heading.

```markdown
# Main heading
## Section heading
### Subsection
#### Smaller heading
```

### 4.2 Bold and italic text

```markdown
**This text is bold**
*This text is italic*
***This text is bold and italic***
```

### 4.3 Lists

Unordered list:

```markdown
- ESP32
- Sensor
- LED
```

Ordered list:

```markdown
1. Connect the board
2. Build the firmware
3. Flash the board
```

Use a hyphen, asterisk or plus sign for an unordered list. Use numbers followed by a period for an ordered list.

### 4.4 Links

```markdown
[ESP-IDF Documentation](https://docs.espressif.com/)
```

The text inside square brackets is displayed. The destination URL goes inside parentheses.

### 4.5 Images

```markdown
![ESP32 development board](images/esp32-board.png)
```

The exclamation mark makes it an image. The text in square brackets is alternative text; the path in parentheses points to the image file.

### 4.6 Inline code and code blocks

Use single backticks for a short code fragment:

```markdown
Use `git status` to check the repository.
```

Use three backticks to create a fenced code block. Add a language name after the opening backticks (such as `c`, `python` or `bash`) to enable syntax highlighting on supported platforms.

````markdown
```c
int main(void)
{
    return 0;
}
```
````

### 4.7 Tables

```markdown
| Component | Purpose |
|---|---|
| ESP32 | Microcontroller |
| LED | Output indicator |
| Resistor | Limits current |
```

A pipe (`|`) separates columns. The row of hyphens separates the header from the table body.

### 4.8 Blockquotes and horizontal rules

```markdown
> Always verify the board pinout before wiring.

---
```

A greater-than symbol creates a blockquote. Three hyphens on a separate line create a horizontal divider.

## 5. A practical example: a small project README

A README is usually the first document someone sees when opening a project repository. Here is a small example written in Markdown:

```markdown
# ESP32 LED Blinker

## Description
A beginner project that makes an LED blink using an ESP32 GPIO pin.

## Hardware
- ESP32 development board
- LED
- Current-limiting resistor
- Jumper wires

## Software
- ESP-IDF
- Visual Studio Code

## Status
Planned - hardware testing has not yet been completed.
```

This example is documentation only. It does not claim that the firmware has already been implemented or tested.

## 6. Where Markdown is commonly used

- **GitHub README:** introduces a repository or project.
- **Project documentation:** explains setup, operation and design.
- **GitHub Wiki:** holds multi-page project knowledge.
- **Issue and Pull Request descriptions:** explains bugs, changes and review requests.
- **Technical notes:** records commands, procedures and learning notes.

## 7. Useful rules and common mistakes

1. Put a space after heading hashes: `# Heading`, not `#Heading`.
2. Leave a blank line around headings, paragraphs, lists and code blocks when needed for predictable rendering.
3. Close fenced code blocks with three backticks.
4. Use the correct language label after the opening backticks for syntax highlighting.
5. Check image and file paths; a broken path means the image or link may not display.
6. Preview the Markdown in VS Code or GitHub before publishing.

## 8. Mini practice exercise

Create a file named `markdown-practice.md` and include all of the following:

1. A main heading named **My Embedded Learning Notes**.
2. A second-level heading named **Topics**.
3. A three-item bullet list: C, ESP32 and MQTT.
4. One bold sentence and one italic sentence.
5. A small table with columns **Topic** and **Purpose**.
6. A C code block containing a simple `main()` function.
7. A link to the official [ESP-IDF documentation](https://docs.espressif.com/).

## 9. Quick knowledge check

1. Which symbol creates a level-one heading?
2. What is the difference between `**text**` and `# text`?
3. Why do we add `c` after the opening triple backticks?
4. What does the exclamation mark do in an image link?
5. What is the usual extension of a Markdown file?

## 10. Summary

Markdown is a simple way to format technical information without needing a word processor or writing extensive HTML. Learn the basic syntax, practise by creating a small `.md` file, and preview it on GitHub. The goal is to communicate technical information clearly and consistently.

**Reference:** [Markdown Guide – Basic Syntax](https://www.markdownguide.org/basic-syntax/) · [GitHub – Writing on GitHub](https://docs.github.com/en/get-started/writing-on-github)
