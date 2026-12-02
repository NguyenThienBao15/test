CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -I src
# main.cpp khong duoc link vao cac test (moi test co main rieng)
SRC := $(filter-out src/main.cpp,$(wildcard src/*.cpp))

CORE_TESTS := test_document test_reader test_loan
M5_TESTS   := test_module5 test_data_load
M6_TESTS   := test_report test_menu
RULE_TESTS := test_borrow_rules
DATA_TESTS := test_sample_data test_corrupt_data
ALL_TESTS  := $(CORE_TESTS) $(M5_TESTS) $(RULE_TESTS) $(M6_TESTS) $(DATA_TESTS)

.PHONY: all test test-m5 test-m6 test-rules test-data test-all run demo asan clean

all: library_demo

# Cac test chay tu thu muc goc project (can data/ va data_corrupt/)
test: $(CORE_TESTS)
	@for t in $(CORE_TESTS); do ./$$t || exit 1; done
test-m5: $(M5_TESTS)
	@for t in $(M5_TESTS); do ./$$t || exit 1; done
test-rules: $(RULE_TESTS)
	@for t in $(RULE_TESTS); do ./$$t || exit 1; done
test-m6: $(M6_TESTS)
	@for t in $(M6_TESTS); do ./$$t || exit 1; done
test-data: $(DATA_TESTS)
	@for t in $(DATA_TESTS); do ./$$t || exit 1; done
test-all: $(ALL_TESTS)
	@for t in $(ALL_TESTS); do ./$$t || exit 1; done; echo "Tat ca $(words $(ALL_TESTS)) test deu qua."

library_demo: $(SRC) src/main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

run: library_demo
	./library_demo data

# Chay kich ban demo (dau vao co san) tren du lieu mau
demo: library_demo
	./library_demo data < demo/kich-ban-demo.txt

# Kiem tra ro ri bo nho / hanh vi khong xac dinh, ghi ket qua vao docs/kiem-tra-ro-ri.txt
asan:
	sh scripts/asan.sh

test_module5: $(SRC) tests/optional/test_module5.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@
test_data_load: $(SRC) tests/optional/test_data_load.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@
test_%: $(SRC) tests/test_%.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(ALL_TESTS) library_demo
