CC=gcc

TARGET_SRV=hello_server_select
TARGET_CLN=hello_client_select

OBJECT_SRV=$(TARGET_SRV).o
OBJECT_CLN=$(TARGET_CLN).o

all:$(TARGET_SRV) $(TARGET_CLN)

$(TARGET_SRV):$(OBJECT_SRV)
	$(CC) -o $@ $(OBJECT_SRV)

$(TARGET_CLN):$(OBJECT_CLN)
	$(CC) -o $@ $(OBJECT_CLN)

%.o:%.c
	$(CC) -c -o $@ $<

clean:
	rm -rf *.o $(TARGET_SRV) $(TARGET_CLN)
