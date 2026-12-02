# Race Management System (C++)

This is a C++ project for managing a sports club: members, races, circuits and participations. It started as a larger object-oriented programming project and grew into a multi-file application with separate classes for each domain entity.

## What's inside

- `include/` and `src/`: the `Socio`, `Carrera`, `Circuito`, `Participacion`, `Fecha` and `Configuracion` classes, plus their collection classes.
- `data/`: sample input files for members, races, circuits and participations.
- `Makefile`: builds the main program and a helper program.

## Build

You need a C++11 compiler and `make`:

```bash
mkdir -p bin obj lib
make
```

## Run

```bash
./bin/MP_Proyecto_Fase4
```

The program reads the sample files from `data/`.

## Notes

The project uses file-based input/output and manual memory management, which is what the course required at the time. The helper program `ActualizaGastoEnParticipaciones` is also built by the Makefile.

## License

MIT — see [LICENSE](LICENSE).
