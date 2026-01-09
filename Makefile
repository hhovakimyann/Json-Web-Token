CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
LIBS = -lssl -lcrypto
INCLUDES = -I../includes

# Add OpenSSL include paths if needed (especially on macOS)
UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    # macOS specific settings
    OPENSSL_PREFIX = $(shell brew --prefix openssl)
    INCLUDES += -I$(OPENSSL_PREFIX)/include
    LIBS += -L$(OPENSSL_PREFIX)/lib
endif

CLIENT_SRCS = src/client_main.cpp src/client.cpp
SERVER_SRCS = src/server_main.cpp src/server.cpp

CLIENT_OBJS = $(CLIENT_SRCS:.cpp=.o)
SERVER_OBJS = $(SERVER_SRCS:.cpp=.o)

CLIENT_EXEC = client
SERVER_EXEC = server

all: $(CLIENT_EXEC) $(SERVER_EXEC)

$(CLIENT_EXEC): $(CLIENT_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)
	rm -f $(CLIENT_OBJS)

$(SERVER_EXEC): $(SERVER_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)
	rm -f $(SERVER_OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(CLIENT_OBJS) $(SERVER_OBJS) $(CLIENT_EXEC) $(SERVER_EXEC)

.PHONY: all clean