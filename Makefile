.PHONY: run-server test libs

ASIO_TAG = asio-1-40-0
CATCH2_TAG = v3.16.1

libs: include/asio.hpp include/catch_amalgamated.hpp include/catch_amalgamated.cpp

include/asio.hpp:
	curl -L -o /tmp/asio.tar.gz https://github.com/chriskohlhoff/asio/archive/refs/tags/$(ASIO_TAG).tar.gz
	rm -rf /tmp/asio-src
	mkdir -p /tmp/asio-src include
	tar -xzf /tmp/asio.tar.gz -C /tmp/asio-src
	cp /tmp/asio-src/*/asio/include/asio.hpp include/asio.hpp
	rm -rf include/asio
	cp -R /tmp/asio-src/*/asio/include/asio include/asio

include/catch_amalgamated.hpp:
	mkdir -p include
	curl -L -o include/catch_amalgamated.hpp https://github.com/catchorg/Catch2/releases/download/$(CATCH2_TAG)/catch_amalgamated.hpp

include/catch_amalgamated.cpp:
	mkdir -p include
	curl -L -o include/catch_amalgamated.cpp https://github.com/catchorg/Catch2/releases/download/$(CATCH2_TAG)/catch_amalgamated.cpp

run-server: libs
	mkdir -p bin
	g++ -std=c++20 -DASIO_STANDALONE -I src -I include \
		src/main.cpp \
		src/server/server.cpp \
		-o bin/server && \
	./bin/server

test: libs
	mkdir -p bin
	g++ -std=c++17 -I src -I include \
		include/catch_amalgamated.cpp \
		tests/field_test.cpp \
		tests/ship_test.cpp \
		src/game/field/field.cpp \
		src/game/ships/ship.cpp \
		-o bin/tests && \
	./bin/tests
