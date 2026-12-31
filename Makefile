.PHONY: run-server test

run-server:
	mkdir -p bin
	g++ -std=c++17 -I src \
		src/main.cpp \
		src/server/server.cpp \
		src/event_loop/event_loop.cpp \
		-o bin/server && \
	./bin/server

test:
	mkdir -p bin
	g++ -std=c++17 -I src -I third_party \
		inlude/catch_amalgamated.cpp \
		tests/field_test.cpp \
		tests/ship_test.cpp \
		src/game/field/field.cpp \
		src/game/ships/ship.cpp \
		-o bin/tests && \
	./bin/tests
