 CC = gcc-12
CFLAGS = -Wall -Wextra -g
LIBS = -lm
TARGET = srmer

SRCS = load_image.c quicksort.c sorter.c stat_calc.c
OBJS = $(SRCS:.c=.o)

# Auto-generate dependency files (.d) for each .c file
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LIBS)

# -MMD -MP tells gcc to auto-generate .d files tracking
# which headers each .c file includes
%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Include the auto-generated dependency files
# The - prefix means "don't error if they don't exist yet"
-include $(DEPS)

clean:
	rm -f $(OBJS) $(TARGET) $(DEPS)