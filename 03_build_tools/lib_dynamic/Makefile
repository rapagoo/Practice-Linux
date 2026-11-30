CC := gcc
TARGET = hi

# libmy.so.0.0.0 : 공유 라이브러리 (soname libmy.so.0)
# 실행: LD_LIBRARY_PATH=. ./hi
$(TARGET): main.o libmy.so
	$(CC) -o $@ main.o -L. -lmy

libmy.so: input.o output.o
	$(CC) -shared -Wl,-soname,libmy.so.0 -o libmy.so.0.0.0 $^
	ln -sf libmy.so.0.0.0 libmy.so.0
	ln -sf libmy.so.0 libmy.so

%.o: %.c
	$(CC) -fPIC -c -o $@ $<

clean:
	rm -f *.o libmy.so* $(TARGET)
