# METODOLOGÍA DE LA PROGRAMACIÓN
#
#
# MAKEFILE FASE 4 - PROYECTO

HOME=.
OBJ=$(HOME)/obj
SRC=$(HOME)/src
LIB=$(HOME)/lib
INCLUDE=$(HOME)/include
BIN=$(HOME)/bin
CXX_STANDARD=-std=c++11

# Compilación del main.cpp y las bibliotecas
all: $(BIN)/MP_Proyecto_Fase4 \
	$(BIN)/ActualizaGastoEnParticipaciones\
     $(LIB)/libSocios.a \
     $(LIB)/libCarreras.a \
     $(LIB)/libParticipaciones.a \
     $(LIB)/libCircuitos.a \
     $(LIB)/libUtils.a

# Regla para main_MP_Proyecto_Fase4
$(BIN)/MP_Proyecto_Fase4: $(OBJ)/main_MP_Proyecto_Fase4.o \
                          $(LIB)/libSocios.a \
                          $(LIB)/libCarreras.a \
                          $(LIB)/libParticipaciones.a \
                          $(LIB)/libCircuitos.a \
                          $(LIB)/libUtils.a \
                          $(LIB)/libConfiguracion.a
	@echo ""
	@echo "Creando main_MP_Proyecto_Fase4"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -o $(BIN)/MP_Proyecto_Fase4 \
	    $(OBJ)/main_MP_Proyecto_Fase4.o -L$(LIB) \
	    -lSocios -lCarreras -lParticipaciones -lCircuitos \
	    -lUtils -lConfiguracion

# Regla para ActualizaGastoEnParticipaciones
$(BIN)/ActualizaGastoEnParticipaciones: $(OBJ)/ActualizaGastoEnParticipaciones.o \
                          $(LIB)/libSocios.a \
                          $(LIB)/libCarreras.a \
                          $(LIB)/libParticipaciones.a \
                          $(LIB)/libCircuitos.a \
                          $(LIB)/libUtils.a \
                          $(LIB)/libConfiguracion.a
	@echo ""
	@echo "Creando ActualizaGastoEnParticipaciones"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -o $(BIN)/ActualizaGastoEnPasticipaciones \
	    $(OBJ)/ActualizaGastoEnParticipaciones.o -L$(LIB) \
	    -lSocios -lCarreras -lParticipaciones -lCircuitos \
	    -lUtils -lConfiguracion

# Reglas para compilar los objetos
$(OBJ)/Socio.o: $(SRC)/Socio.cpp $(INCLUDE)/Socio.h
	@echo ""
	@echo "Creando Socio.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Socio.o \
	    $(SRC)/Socio.cpp -I$(INCLUDE)

$(OBJ)/Carrera.o: $(SRC)/Carrera.cpp $(INCLUDE)/Carrera.h
	@echo ""
	@echo "Creando Carrera.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Carrera.o \
	    $(SRC)/Carrera.cpp -I$(INCLUDE)

$(OBJ)/Fecha.o: $(SRC)/Fecha.cpp $(INCLUDE)/Fecha.h
	@echo ""
	@echo "Creando Fecha.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Fecha.o \
	    $(SRC)/Fecha.cpp -I$(INCLUDE)

$(OBJ)/Participacion.o: $(SRC)/Participacion.cpp \
                        $(INCLUDE)/Participacion.h
	@echo ""
	@echo "Creando Participacion.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Participacion.o \
	    $(SRC)/Participacion.cpp -I$(INCLUDE)

$(OBJ)/main_MP_Proyecto_Fase4.o: $(SRC)/main_MP_Proyecto_Fase4.cpp \
                                 $(INCLUDE)/Socio.h \
                                 $(INCLUDE)/Carrera.h \
                                 $(INCLUDE)/Fecha.h \
                                 $(INCLUDE)/utils.h
	@echo ""
	@echo "Creando main_MP_Proyecto_Fase4.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/main_MP_Proyecto_Fase4.o \
	    $(SRC)/main_MP_Proyecto_Fase4.cpp -I$(INCLUDE)

$(OBJ)/ActualizaGastoEnParticipaciones.o: $(SRC)/ActualizaGastoEnParticipaciones.cpp \
                                 $(INCLUDE)/Socio.h \
                                 $(INCLUDE)/Carrera.h \
                                 $(INCLUDE)/Fecha.h \
                                 $(INCLUDE)/utils.h
	@echo ""
	@echo "Creando ActualizaGastoEnParticipaciones.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/ActualizaGastoEnParticipaciones.o \
	    $(SRC)/ActualizaGastoEnParticipaciones.cpp -I$(INCLUDE)

# Reglas para crear las bibliotecas
$(LIB)/libSocios.a: $(OBJ)/Socios.o $(OBJ)/Socio.o
	@echo ""
	@echo "Creando la biblioteca Socios"
	@echo "Espere, por favor..."
	@echo ""
	ar -rvs $(LIB)/libSocios.a $(OBJ)/Socios.o $(OBJ)/Socio.o

$(LIB)/libCarreras.a: $(OBJ)/Carreras.o $(OBJ)/Carrera.o
	@echo ""
	@echo "Creando la biblioteca Carreras"
	@echo "Espere, por favor..."
	@echo ""
	ar -rvs $(LIB)/libCarreras.a $(OBJ)/Carreras.o $(OBJ)/Carrera.o

$(LIB)/libParticipaciones.a: $(OBJ)/Participaciones.o \
                             $(OBJ)/Fecha.o \
                             $(OBJ)/Participacion.o
	@echo ""
	@echo "Creando la biblioteca Participaciones"
	@echo "Espere, por favor..."
	@echo ""
	ar -rvs $(LIB)/libParticipaciones.a \
	        $(OBJ)/Participaciones.o $(OBJ)/Fecha.o \
	        $(OBJ)/Participacion.o

$(LIB)/libCircuitos.a: $(OBJ)/Circuitos.o $(OBJ)/Circuito.o
	@echo ""
	@echo "Creando la biblioteca Circuitos"
	@echo "Espere, por favor..."
	@echo ""
	ar -rvs $(LIB)/libCircuitos.a \
	        $(OBJ)/Circuitos.o $(OBJ)/Circuito.o

$(LIB)/libUtils.a: $(OBJ)/utils.o
	@echo ""
	@echo "Creando la biblioteca Utils"
	@echo "Espere, por favor..."
	@echo ""
	ar -rvs $(LIB)/libUtils.a $(OBJ)/utils.o

$(LIB)/libConfiguracion.a: $(OBJ)/Configuracion.o
	@echo ""
	@echo "Creando biblioteca: libConfiguracion.a"
	@echo ""
	ar rvs $(LIB)/libConfiguracion.a $(OBJ)/Configuracion.o

# Reglas para compilar las clases
$(OBJ)/Socios.o: $(SRC)/Socios.cpp $(INCLUDE)/Socios.h
	@echo ""
	@echo "Creando Socios.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Socios.o \
	    $(SRC)/Socios.cpp -I$(INCLUDE)

$(OBJ)/Carreras.o: $(SRC)/Carreras.cpp $(INCLUDE)/Carreras.h
	@echo ""
	@echo "Creando Carreras.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Carreras.o \
	    $(SRC)/Carreras.cpp -I$(INCLUDE)

$(OBJ)/Participaciones.o: $(SRC)/Participaciones.cpp \
                          $(INCLUDE)/Participaciones.h
	@echo ""
	@echo "Creando Participaciones.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Participaciones.o \
	    $(SRC)/Participaciones.cpp -I$(INCLUDE)

# Reglas para compilar Circuitos
$(OBJ)/Circuitos.o: $(SRC)/Circuitos.cpp $(INCLUDE)/Circuitos.h
	@echo ""
	@echo "Creando Circuitos.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Circuitos.o \
	    $(SRC)/Circuitos.cpp -I$(INCLUDE)

# Reglas para compilar Circuito
$(OBJ)/Circuito.o: $(SRC)/Circuito.cpp $(INCLUDE)/Circuito.h
	@echo ""
	@echo "Creando Circuito.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/Circuito.o \
	    $(SRC)/Circuito.cpp -I$(INCLUDE)

# Reglas para compilar Configuracion
$(OBJ)/Configuracion.o: $(SRC)/Configuracion.cpp \
                        $(INCLUDE)/Configuracion.h
	@echo ""
	@echo "Creando objeto: Configuracion.o"
	@echo ""
	g++ $(CXX_STANDARD) -I$(INCLUDE) -c $(SRC)/Configuracion.cpp \
	    -o $(OBJ)/Configuracion.o

# Reglas para compilar utils
$(OBJ)/utils.o: $(SRC)/utils.cpp $(INCLUDE)/utils.h
	@echo ""
	@echo "Creando utils.o"
	@echo "Espere, por favor..."
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/utils.o \
	    $(SRC)/utils.cpp -I$(INCLUDE)

# Limpieza de objetos y bibliotecas
clean: clean-obj clean-lib
	@echo ""
	@echo "Limpieza completada con éxito"
	@echo ""

clean-obj:
	@echo ""
	@echo "Eliminando Objetos..."
	@echo ""
	-rm $(OBJ)/*.o

clean-lib:
	@echo ""
	@echo "Eliminando Bibliotecas..."
	@echo ""
	-rm $(LIB)/*.a

mr.proper: clean
	@echo ""
	@echo "Eliminando ejecutables..."
	@echo "There's no clean like Mr. Clean."
	@echo ""
	-rm $(BIN)/*