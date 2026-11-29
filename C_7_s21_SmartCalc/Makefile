.PHONY: install uninstall dvi dist test check valgrind clean git

SHELL=/bin/bash 
CC=gcc -D_POSIX_C_SOURCE=200809L
CFLAGS=-Wall -Werror -Wextra -ggdb -std=c11

OS=$(shell uname -s)
ifeq ($(OS),Linux)
CHECK_LDFLAGS=-lcheck -lgcov --coverage -lsubunit -lrt -lpthread
LDFLAGS=-lm
endif
ifeq ($(OS),Darwin)   
CHECK_LDFLAGS=-lcheck -lgcov --coverage
LDFLAGS=
endif

GCOV_CFLAGS=-fprofile-arcs -ftest-coverage 
GTK_CFLAGS=`pkg-config --cflags gtk+-3.0`
GTK_LDFLAGS=`pkg-config --libs gtk+-3.0`

STATICLIB=smart_calc.a
DIROBJ=./obj
DIRFUNCTESTS=./tests
DIRGCOV=./gcov
DIRGENHTML=./genhtml
APPNAME=Smart_Calc
DIRBUILD=./build
DIRDIST=./dist

all: install

install:
	
	mkdir -p $(DIRBUILD)
	$(CC) $(GTK_CFLAGS) ./smart_calc.c ./modules/*.c ./gtk/*.c $(LDFLAGS) $(GTK_LDFLAGS) -o $(DIRBUILD)/$(APPNAME)
	cp ./gui.glade $(DIRBUILD)
	cp ./readme.md $(DIRBUILD)

uninstall:
	rm -drf $(DIRBUILD)
	
dvi:
	open ./readme.md

dist:
	rm -drf $(DIRDIST)
	mkdir -p $(DIRDIST)
	cp  $(DIRBUILD)/$(APPNAME) $(DIRDIST)
	cp ./gui.glade $(DIRDIST)
	cp ./readme.md $(DIRDIST)
	cd $(DIRDIST) && tar cvzf $(APPNAME)_v1.0.tgz *
	rm $(DIRDIST)/$(APPNAME)
	rm $(DIRDIST)/gui.glade
	rm $(DIRDIST)/readme.md
		
$(STATICLIB):

	$(CC) $(CFLAGS) -c ./modules/*.c  $(LDFLAGS)
	ar r $(STATICLIB) ./*.o
	rm -f ./*.o

test: $(STATICLIB)

	$(CC) $(CFLAGS) $(GCOV_CFLAGS) -c ./modules/*.c $(LDFLAGS)
	$(CC) $(CFLAGS) -c ./modules_test/*.c  $(LDFLAGS)
	
	mkdir -p $(DIROBJ)  
	mv -f *.o $(DIROBJ)

	mkdir -p $(DIRFUNCTESTS)

	$(CC) $(CFLAGS)  $(DIROBJ)/stack.o $(DIROBJ)/stack_test.o $(STATICLIB) $(CHECK_LDFLAGS) $(LDFLAGS) -o $(DIRFUNCTESTS)/stack_test 
	$(CC) $(CFLAGS)  $(DIROBJ)/inp_str_to_stack.o $(DIROBJ)/inp_str_to_stack_test.o $(STATICLIB) $(CHECK_LDFLAGS) $(LDFLAGS) -o $(DIRFUNCTESTS)/inp_str_to_stack_test
	$(CC) $(CFLAGS)  $(DIROBJ)/shunting_yard_algorithm.o $(DIROBJ)/shunting_yard_algorithm_test.o $(STATICLIB) $(CHECK_LDFLAGS) $(LDFLAGS) -o $(DIRFUNCTESTS)/shunting_yard_algorithm_test
	$(CC) $(CFLAGS)  $(DIROBJ)/calculation_from_stack.o $(DIROBJ)/calculation_from_stack_test.o $(STATICLIB) $(CHECK_LDFLAGS) $(LDFLAGS) -o $(DIRFUNCTESTS)/calculation_from_stack_test 
	$(CC) $(CFLAGS)  $(DIROBJ)/calculator.o $(DIROBJ)/calculator_test.o $(STATICLIB) $(CHECK_LDFLAGS) $(LDFLAGS) -o $(DIRFUNCTESTS)/calculator_test 

	make run_test

run_test:

	$(DIRFUNCTESTS)/stack_test
	$(DIRFUNCTESTS)/inp_str_to_stack_test
	$(DIRFUNCTESTS)/shunting_yard_algorithm_test
	$(DIRFUNCTESTS)/calculation_from_stack_test 
	$(DIRFUNCTESTS)/calculator_test

gcov_report:

	mkdir -p $(DIRGCOV)
	gcov ./modules/*.c -o ./
	mv -f ./*.gcov $(DIRGCOV)
	mv -f ./*.gcda $(DIRGCOV)
	mv -f ./*.gcno $(DIRGCOV)
	lcov -d $(DIRGCOV) -c -o ./html.info
	genhtml -o $(DIRGENHTML) ./html.info
	open $(DIRGENHTML)/index.html
	
check:

	cp ../materials/linters/.clang-format ./
	clang-format -style=Google -n ./*.c ./*.h
	clang-format -style=Google -i ./*.c ./*.h
	clang-format -style=Google -n ./modules/*.c ./modules/*.h 
	clang-format -style=Google -i ./modules/*.c ./modules/*.h 
	clang-format -style=Google -n ./modules_test/*.c ./modules_test/*.h
	clang-format -style=Google -i ./modules_test/*.c ./modules_test/*.h
	clang-format -style=Google -n ./gtk/*.c
	clang-format -style=Google -i ./gtk/*.c
	cppcheck --enable=all --suppress=missingIncludeSystem ./*.c ./*.h ./modules/*.c ./modules/*.c ./modules_test/*.c ./modules_test/*.h gtk/*.c
	
	rm -f .clang-format
	
valgrind: clean test

	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/stack_test
	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/inp_str_to_stack_test
	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/shunting_yard_algorithm_test
	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/calculation_from_stack_test
	valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all $(DIRFUNCTESTS)/calculator_test
	
clean:

	rm -f ./*.out
	rm -f ./*.o
	rm -f ./*.a
	rm -f ./*.gc*
	
	rm -drf $(DIROBJ)
	rm -drf $(DIRFUNCTESTS)
	rm -drf $(DIRGCOV)
	rm -drf $(DIRGENHTML)
	rm -f ./*.info

	rm -drf $(DIRDIST)

git: clean check

	git status
	git add ./Makefile
	git add ./readme.md
	git add ./*.c ./*.h
	git add ./modules/*.c ./modules/*.h
	git add ./modules_test/*.c ./modules_test/*.h
	git add ./gtk/*.c
	git add ./gui.glade
	git status
	git commit -m"FINAL"
	git push origin develop