// Self-checking tests: `make test`
#include "table.h"
#include "bst.h"
#include "hashtable.h"

#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>

using namespace std;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            cout << "FAIL line " << __LINE__ << ": " << #cond << endl;    \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static string str(const Table& table) {
    ostringstream os;
    os << table;
    return os.str();
}

// Random inserts, removals and lookups, checked against std::set
static void testHashTableAgainstSet() {
    srand(2012);
    HashTable<int> table(1, 0.5);
    set<int> reference;
    for (int i = 0; i < 20000; ++i) {
        int value = rand() % 2000;
        if (rand() % 3 == 0) {
            CHECK(table.remove(value) == (reference.erase(value) == 1));
        } else {
            CHECK(table.insert(value) == reference.insert(value).second);
        }
        CHECK(table.size() == (int)reference.size());
    }
    for (int value = 0; value < 2000; ++value) {
        CHECK(table.exists(value) == (reference.count(value) == 1));
    }
    vector<int> values = table.to_vector();
    CHECK(set<int>(values.begin(), values.end()) == reference);
}

static void testHashTableCopies() {
    HashTable<string> a(1, 0.5), b, c;
    a.insert("x");
    a.insert("y");
    c = b = a;  // operator= has to return *this
    a.remove("x");
    CHECK(!a.exists("x"));
    CHECK(b.exists("x") && b.size() == 2);
    CHECK(c.exists("y") && c.size() == 2);
    c = *&c;
    CHECK(c.size() == 2);
}

static void testBstBounds() {
    BST<int, int> bst;
    for (int i = 0; i < 10; ++i) bst.insert(i, i);
    CHECK(bst.getInorder().size() == 10);
    CHECK(bst.getInorderWithUpperBound(4).size() == 4);  // exclusive
    CHECK(bst.getInorderWithLowerBound(4).size() == 5);  // exclusive
}

static Table sampleTable() {
    Table table;
    table.addPrimitiveColumn<int>("pa3_id", -1);
    table.addPrimitiveColumn<string>("name", "none");
    table.addListColumn<string>("tags", {});
    table.addEntry(Entry().setPrimitiveField<int>("pa3_id", 1).setPrimitiveField<string>("name", "a").addItemToListField<string>("tags", "t"));
    table.addEntry(Entry().setPrimitiveField<int>("pa3_id", 2).setPrimitiveField<string>("name", "b").addItemToListField<string>("tags", "t"));
    return table;
}

static void testTableCopiesKeepIndexes() {
    Table original = sampleTable();
    string expected = str(original.filter<int>("pa3_id") == 1);
    CHECK(expected.find("\"a\"") != string::npos);

    Table copied(original);
    CHECK(str(copied) == str(original));
    CHECK(str(copied.filter<int>("pa3_id") == 1) == expected);
    CHECK(str(copied.filter<string>("name") == "a") == expected);

    // Assigning must replace the old rows, not add to them
    Table assigned = sampleTable();
    assigned = original;
    CHECK(str(assigned) == str(original));
    CHECK(str(assigned.filter<int>("pa3_id") == 1) == expected);
}

static void testFiltersChain() {
    Table table = sampleTable();
    Table tagged = table.filter<string>("tags") == "t";
    CHECK(str(tagged.filter<string>("name") == "b").find("\"b\"") != string::npos);
}

static void testLateColumnUsesStoredValue() {
    Table table;
    table.addEntry(Entry().setPrimitiveField<string>("name", "a"));
    table.addPrimitiveColumn<string>("name", "none");
    CHECK(str(table.filter<string>("name") == "a") == str(table));
    CHECK(str(table.filter<string>("name") == "none") == "Table is empty.");
}

static void testPrintWithMissingId() {
    Table table;
    table.addPrimitiveColumn<int>("pa3_id", -1);
    table.addEntry(Entry());
    table.addEntry(Entry().setPrimitiveField<int>("pa3_id", 3));
    CHECK(str(table).find("pa3_id: -1") < str(table).find("pa3_id: 3"));
}

int main() {
    testHashTableAgainstSet();
    testBstBounds();
    testTableCopiesKeepIndexes();
    testFiltersChain();
    testLateColumnUsesStoredValue();
    testHashTableCopies();
    testPrintWithMissingId();
    if (failures) {
        cout << failures << " check(s) failed" << endl;
        return 1;
    }
    cout << "All checks passed" << endl;
    return 0;
}
