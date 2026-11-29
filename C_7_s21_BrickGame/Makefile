.PHONY: check clean dvi

SHELL=/bin/bash
CC=gcc -D_POSIX_C_SOURCE=200809L
CFLAGS=-Wall -Werror -Wextra -ggdb -std=c11

GCOV_CFLAGS=-fprofile-arcs -ftest-coverage

OS=$(shell uname -s)
ifeq ($(OS),Linux)
CHECKLDFLAGS=-lcheck -lgcov --coverage -lsubunit -lrt -lpthread
LDFLAGS=-lncurses -lm
endif
ifeq ($(OS),Darwin)   
CHECKLDFLAGS=-lcheck -lgcov --coverage
LDFLAGS=-lncurses
endif

STATICLIB=tetris.a
DIROBJ=./obj
DIRFUNCTESTS=./tests
DIRGCOV=./gcov
DIRGENHTML=./genhtml
APPNAME=Tetris
DIRBUILD=./build
DIRDIST=./dist

all: install

install:
	
	mkdir -p $(DIRBUILD)
	$(CC)  $(CFFLAGS) ./gui/cli/*.c ./brick_game/tetris/*.c  $(LDFLAGS) -o $(DIRBUILD)/$(APPNAME)

uninstall:
	rm -drf $(DIRBUILD)

run:
	$(DIRBUILD)/$(APPNAME)

dvi:
	open ./readme.md

dist:
	rm -drf $(DIRDIST)
	mkdir -p $(DIRDIST)
	cp  $(DIRBUILD)/$(APPNAME) $(DIRDIST)
	cp ./readme.md $(DIRDIST)
	cd $(DIRDIST) && tar cvzf $(APPNAME)_v1.0.tgz *
	rm $(DIRDIST)/$(APPNAME)
	rm $(DIRDIST)/readme.md

$(STATICLIB):

	$(CC) $(CFLAGS) -c ./brick_game/tetris/*.c 
	ar r $(STATICLIB) ./*.o
	rm -f ./*.o

test: $(STATICLIB)

	$(CC) $(CFLAGS) $(GCOV_CFLAGS) -c ./brick_game/tetris/*.c 
	$(CC) $(CFLAGS) -c ./test/*.c
	mkdir -p $(DIROBJ)  
	mv -f *.o $(DIROBJ)

	$(CC) $(CFLAGS)  $(DIROBJ)/tetris_backend.o $(DIROBJ)/tetris_backend_test.o $(STATICLIB) $(CHECKLDFLAGS) $(LDFLAGS) -o tetris_backend_test

	mkdir -p $(DIRFUNCTESTS)  
	mv -f *_test $(DIRFUNCTESTS) 
	make run_test

run_test:

	$(DIRFUNCTESTS)/tetris_backend_test

gcov_report:

	mkdir -p $(DIRGCOV)
	gcov ./brick_game/tetris/*.c -o ./
	mv -f *.gcov $(DIRGCOV)
	mv -f *.gcda $(DIRGCOV)
	mv -f *.gcno $(DIRGCOV)
	lcov -d $(DIRGCOV) -c -o ./html.info
	genhtml -o $(DIRGENHTML) html.info
	open $(DIRGENHTML)/index.html
	
check:

	cp ./../materials/linters/.clang-format ./

	clang-format -style=Google -n ./brick_game/tetris/*.c ./brick_game/tetris/*.h
	clang-format -style=Google -i ./brick_game/tetris/*.c ./brick_game/tetris/*.h
	clang-format -style=Google -n ./gui/cli/*.c ./gui/cli/*.h
	clang-format -style=Google -i ./gui/cli/*.c ./gui/cli/*.h
	clang-format -style=Google -n ./test/*.c ./test/*.h
	clang-format -style=Google -i ./test/*.c ./test/*.h
	cppcheck --enable=all --suppress=missingIncludeSystem ./brick_game/tetris/*.c ./brick_game/tetris/*.h ./gui/cli/*.c ./gui/cli/*.h ./test/*.c ./test/*.h

	rm -f .clang-format
	
valgrind:

	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/tetris_backend_test
	
clean:

	rm -f *.a
	rm -f *.gc*
	rm -f *.txt

	rm -drf $(DIROBJ)
	rm -drf $(DIRFUNCTESTS)
	rm -drf $(DIRGCOV)
	rm -drf $(DIRGENHTML)
	rm -f *.info

	rm -drf $(DIRDIST)
	
git: uninstall clean

	git status
	git add *
	git commit -m"asd"
	git push origin develop