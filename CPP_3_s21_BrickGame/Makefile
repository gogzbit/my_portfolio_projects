.PHONY: uninstall check clean

CC=g++
CFLAGS=-Wall -Werror -Wextra -ggdb -std=c++17
GCOVFLAGS=-fprofile-arcs -ftest-coverage -fno-elide-constructors

OS=$(shell uname -s)
ifeq ($(OS),Linux)
LDFLAGS=-lncurses -lm
LDFLAGS_TESTS=-lgtest -pthread -lgcov --coverage 
endif
ifeq ($(OS),Darwin)   
LDFLAGS=-lncurses
LDFLAGS_TESTS=-lgtest -pthread -lgcov --coverage
endif

DIRTMP_INST=./tmp_install
DIRBUILD=./build
DIRDIST=./dist
APPNAME_DESKTOP=Brick_game_Desktop
APPNAME_CLI=Brick_game_Cli
DIRGCOV=./gcov
DIRGENHTML=./genhtml

all: install clean dist clean dvi 

build: all

rebuild: clean all

test:
	$(CC) $(CFLAGS) $(GCOVFLAGS)  -c ./brick_game/snake/*.cpp
	$(CC) $(CFLAGS) -c ./tests/model_controller_tests.cpp ./brick_game/tetris/*.c 
	$(CC) ./*.o $(LDFLAGS_TESTS) -o ./tests.out
	./tests.out

gcov_report:
	mkdir -p $(DIRGCOV)
	gcov ./brick_game/snake/*.cpp -o ./ 
	mv -f *.gcov $(DIRGCOV)
	mv -f *.gcda $(DIRGCOV)
	mv -f *.gcno $(DIRGCOV)
	lcov  -d $(DIRGCOV) -c -o ./html.info
	lcov --remove html.info '/usr/include/*' -o filtered_html.info
	genhtml -o $(DIRGENHTML) filtered_html.info
	open $(DIRGENHTML)/index.html

check:
	clear 

	cp ../materials/linters/.clang-format ./
	
	clang-format -style=Google -n ./brick_game/snake/*.cpp ./brick_game/snake/*.h
	clang-format -style=Google -i ./brick_game/snake/*.cpp ./brick_game/snake/*.h
	clang-format -style=Google -n ./gui/desktop/*.cpp ./gui/desktop/*.h
	clang-format -style=Google -i ./gui/desktop/*.cpp ./gui/desktop/*.h
		
	clang-format -style=Google -n ./brick_game/tetris/*.c ./brick_game/tetris/*.h
	clang-format -style=Google -i ./brick_game/tetris/*.c ./brick_game/tetris/*.h
	clang-format -style=Google -n ./gui/cli/*.cpp ./gui/cli/*.c ./gui/cli/*.h 
	clang-format -style=Google -i ./gui/cli/*.cpp ./gui/cli/*.c ./gui/cli/*.h 

	clang-format -style=Google -n ./tests/*.cpp ./tests/*.h
	clang-format -style=Google -i ./tests/*.cpp ./tests/*.h

#	cppcheck --enable=all --suppress=missingIncludeSystem --language=c++ --std=c++17 ./gui/desktop/*.cpp ./brick_game/snake/*.cpp ./brick_game/tetris/*.c
#	cppcheck --enable=all --suppress=missingIncludeSystem --language=c++ --std=c++17 ./gui/cli/*.cpp ./gui/cli/*.c ./brick_game/snake/*.cpp ./brick_game/tetris/*.c
	
#   ? ADD QT INCLUDE FOR <QLIBS>. Perhaps unused warning disappear
#	with --suppress=unusedFunction --suppress=unusedStructMember --suppress=unmatchedSuppression:
	cppcheck --enable=all --suppress=missingIncludeSystem --suppress=unusedFunction --suppress=unmatchedSuppression --language=c++ --std=c++17 ./gui/desktop/*.cpp ./brick_game/snake/*.cpp ./brick_game/tetris/*.c
	cppcheck --enable=all --suppress=missingIncludeSystem --suppress=unusedFunction --suppress=unmatchedSuppression --language=c++ --std=c++17 ./gui/cli/*.cpp ./gui/cli/*.c ./brick_game/snake/*.cpp ./brick_game/tetris/*.c

	rm -f .clang-format
	
install: install_desktop install_cli

install_desktop:
	mkdir -p $(DIRTMP_INST)
	mkdir -p $(DIRBUILD)
	cp -r ./gui $(DIRTMP_INST)
	cp -r ./brick_game $(DIRTMP_INST)
	cd $(DIRTMP_INST)/gui/desktop && /usr/bin/qmake6 && make 
	cp $(DIRTMP_INST)/gui/desktop/Snake $(DIRBUILD)/$(APPNAME_DESKTOP)

install_cli:
	mkdir -p $(DIRBUILD)
	$(CC) $(CFLAGS) ./gui/cli/*.cpp ./gui/cli/*.c ./brick_game/snake/*.cpp ./brick_game/tetris/*.c* $(LDFLAGS) -o $(DIRBUILD)/$(APPNAME_CLI)

uninstall:
	rm -drf $(DIRBUILD)

dist:
	rm -drf $(DIRDIST)
	mkdir -p $(DIRDIST)
	cp  $(DIRBUILD)/$(APPNAME_DESKTOP) $(DIRDIST)
	cp  $(DIRBUILD)/$(APPNAME_CLI) $(DIRDIST)
	cp ./readme.md $(DIRDIST)
	cd $(DIRDIST) && tar cvzf CPP3_BrickGame_v2.0-1.tgz *
	rm $(DIRDIST)/$(APPNAME_DESKTOP)
	rm $(DIRDIST)/$(APPNAME_CLI)
	rm $(DIRDIST)/readme.md
		
dvi:
	open ./readme.md

valgrind:
#	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all ./tests.out

	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all ./tests.out 2>>1.txt
	grep ERROR 1.txt

clean:
	rm -f *.txt
	rm -f *.a
	rm -f *.o
	rm -f *.out
	rm -f *.gcno
	rm -f *.gcda
	rm -f *.info
	rm -drf $(DIRTMP_INST)
	rm -drf $(DIRDIST)
	rm -drf $(DIRGCOV)
	rm -drf $(DIRGENHTML)

git: uninstall clean
	clear
	git status
	git add *
	git commit -m"FINAL"
	git push origin develop