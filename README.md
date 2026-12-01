# Race Management System – C++ OOP Project

## Overview
Race Management System is a modular C++ application for managing sports club data, including members, races, circuits, and participations. The project focuses on object-oriented modeling, file-based data handling, and maintainable code organization. It reflects the ability to build and evolve a medium-sized codebase with multiple interconnected domain entities.

## Features
- **Domain entity management**: handles Socio, Carrera, Circuito, Participacion, and their collections.
- **File-based input/output**: loads and processes structured data files.
- **Modular C++ design**: separated headers and implementation files for each component.
- **Configurable execution**: uses configuration/data files for race and participation processing.

## Technologies
- C++
- Standard Template Library
- Makefile
- File parsing and formatted I/O

## Project Structure
```text
race-management-system-cpp/
├── src/            # C++ implementation files
├── include/        # Class declarations and interfaces
├── data/           # Sample configuration and input data
├── docs/           # Documentation
├── Makefile
├── .gitignore
└── README.md
```

## Installation
### Prerequisites
- C++17-compatible compiler
- Make

### Clone
```bash
git clone <repository-url>
cd race-management-system-cpp
```

## Build
```bash
make
```

## Usage
Run the generated executable according to the provided Makefile target and sample data files in `data/`.

Example:
```bash
./bin/main_MP_Proyecto_Fase4
```

> Note: executable names/targets may vary depending on the selected Makefile configuration.

## Learning Outcomes
- Designed a multi-class C++ system with clear domain boundaries.
- Implemented file parsing and data transformation workflows.
- Managed compilation and project structure in a medium-sized codebase.
- Practiced debugging, modularity, and incremental software development.

## Future Improvements
- Add unit and integration tests.
- Modernize memory and ownership with RAII and modern C++ idioms.
- Replace raw file parsing with robust validation and error handling.
- Add CLI arguments and clearer user documentation.

## Attribution
See [ATTRIBUTION.md](ATTRIBUTION.md) for course/student attribution notes.

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE).
