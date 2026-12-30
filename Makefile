.PHONY: run

run-server:
	mkdir -p bin
	g++ -std=c++17 -I src \
		src/main.cpp \
		src/server/server.cpp \
		src/event_loop/event_loop.cpp \
		-o bin/server && \
	./bin/server