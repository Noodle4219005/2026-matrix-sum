CC = mpicc
CFLAGS = -O2 -Wall
TARGET = matrix_sum
SRC = matrix_sum.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
        bash -c 'source /share/hpc-camp/load_spack.sh && \
                spack load openmpi@5.0.10 && \
                $(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lm'

clean:
        rm -f $(TARGET)
