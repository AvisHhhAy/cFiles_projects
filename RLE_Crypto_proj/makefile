CC = gcc
TARGET = prog.exe
SRCS = file_io.c rle_list.c crypto.c main.c 

$(TARGET): $(SRCS)
			$(CC) $(SRCS) -o $(TARGET)


crypto.o: crypto.c crypto.h crypto.c common.h status.h
File_io.o: File_io.c File_io.h common.h status.h
main.o: main.c File_io.h common.h status.h rle_list.h crypto.h crypto.c
rle_list.o: rle_list.c rle_list.h common.h status.h File_io.h

clean:
		rm -f $(TARGET)