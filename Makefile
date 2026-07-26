CC = mpicc
CFLAGS = -O2 -Wall
TARGET = matrix_sum
SRC = matrix_sum.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	source /share/hpc-camp/load_spack.sh
	spack load openmpi@5.0.10
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lm -lm

clean:
	rm -f $(TARGET)

# run:
# 	mpirun -n 1 ./$(TARGET)
# 	mpirun -n 2 ./$(TARGET)
# 	mpirun -n 4 ./$(TARGET)

# run8:
# 	mpirun -n 8 ./$(TARGET)
