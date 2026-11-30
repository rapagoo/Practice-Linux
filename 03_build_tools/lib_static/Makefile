CC := gcc
TARGET = hi

# libmy.a : input.o, output.o 를 묶은 정적 라이브러리
$(TARGET): main.o libmy.a
	$(CC) -o $@ main.o -L. -lmy

libmy.a: input.o output.o
	ar rcs $@ $^

%.o: %.c
	$(CC) -c -o $@ $<

clean:
	rm -f *.o *.a $(TARGET)
