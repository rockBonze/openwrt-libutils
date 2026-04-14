CC ?= cc
CFLAGS ?= -O2
LDFLAGS ?=

TARGET := libutils.so.1.0.0
SONAME := libutils.so.1
LINK := libutils.so
OBJS := utils.o utils_time.o utils_uci.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -shared -Wl,-soname,$(SONAME) $(LDFLAGS) -o $@ $(OBJS) -luci
	ln -sf $(TARGET) $(SONAME)
	ln -sf $(SONAME) $(LINK)

%.o: %.c
	$(CC) $(CFLAGS) -fPIC -Wall -Wextra -c -o $@ $<

clean:
	rm -f $(TARGET) $(SONAME) $(LINK) $(OBJS)
