CC:=gcc

OBJECT = input.o output.o main.o
TARGET = hi
#hi:input.o output.o main.o
$(TARGET): $(OBJECT)
	$(CC) -o $@ $(OBJECT)
%.o: %.c
#input.o:input.c
	$(CC) -c -o $@ $<

clean:
	rm -f *.o $(TARGET)
