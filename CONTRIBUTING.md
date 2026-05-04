# Contributing to Paradox

## Commit Messages

This project follows [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/).

### Format

```
<type>(<scope>): <description>
```

### Examples

```
feat(core): add audio processing utilities
feat(editor): add plugin parameter controls

fix(core): resolve memory leak in application shutdown
fix(audio): correct sample rate handling

refactor(core): simplify Application lifecycle API
refactor(logging): consolidate color definitions

docs: add build instructions to README
docs(core): document Logger interface

build: add JUCE as submodule
build(premake): configure editor project

chore: remove unused includes
chore(logging): clean up formatting
```

### Scopes

| Scope | Description |
|-------|-------------|
| `core` | Core engine systems (Logger, etc.) |
| `logging` | Logging subsystem |
| `audio` | Audio processing systems |
| `editor` | ParadoxEditor application |
| `build` | Build system, premake |

## Code Style

- Tabs for indentation
- PascalCase for types, functions, public members
- m_PascalCase for private members
- UPPER_SNAKE_CASE for macros
