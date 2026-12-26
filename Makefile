CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g -Isrc
SRC     = $(filter-out src/main.c, $(wildcard src/*.c))
TESTS   = $(patsubst tests/%.c,build/%,$(wildcard tests/test_*.c))

all: biblioc

biblioc: $(wildcard src/*.c) $(wildcard src/*.h)
	$(CC) $(CFLAGS) src/*.c -o $@

build/%: tests/%.c $(SRC) $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $< $(SRC) -o $@

# make test       : compile et lance tous les tests
# make test P=2   : un seul palier (tests/test_p2.c)
test: $(if $(P),build/test_p$(P),$(TESTS))
	@for t in $(if $(P),build/test_p$(P),$(TESTS)); do echo "== $$t"; ./$$t || exit 1; done
	@echo "Tous les tests demandes sont passes."

# Detection d'erreurs memoire : AddressSanitizer + UBSan
asan:
	$(CC) $(CFLAGS) -fsanitize=address,undefined src/*.c -o biblioc_asan

# Fuites (programme compile sans -fsanitize) : valgrind --leak-check=full ./biblioc < scenario.txt
clean:
	rm -rf build biblioc biblioc_asan *.tmp rejets.txt

.PHONY: all test asan clean
