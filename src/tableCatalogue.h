#include "table.h"
#include "matrix.h"
#include "hash.h"
#include "btree.h"
/**
 * @brief The TableCatalogue acts like an index of tables existing in the
 * system. Everytime a table is added(removed) to(from) the system, it needs to
 * be added(removed) to(from) the tableCatalogue. 
 *
 */
class TableCatalogue
{

    unordered_map<string, Table*> tables;

public:
    TableCatalogue() {}
    void insertTable(Table* table);
    void deleteTable(string tableName);
    Table* getTable(string tableName);
    bool isTable(string tableName);
    bool isColumnFromTable(string columnName, string tableName);
    void print();
    ~TableCatalogue();
};

class MatrixCatalogue
{

    unordered_map<string, Matrix*> tables;

public:
    MatrixCatalogue() {}
    void insertTable(Matrix* table);
    void deleteTable(string tableName);
    Matrix* getTable(string tableName);
    bool isTable(string tableName);
    bool isColumnFromTable(string columnName, string tableName);
    void print();
    ~MatrixCatalogue();
};

class HashIndexCatalogue
{
public:
    HashIndexCatalogue() {}
    unordered_map<string, HashMapTable*> hashindex;
    // unordered_map<string, HashMapTable*> BTREEindex;
    void insertHash(string tablename, HashMapTable* hashmaptable);
    HashMapTable* getHash(string tableName);
};

class BPtreeIndexCatalogue
{
public:
    BPtreeIndexCatalogue() {}
    unordered_map<string, BPTree*> bptreeindex;
    // unordered_map<string, HashMapTable*> BTREEindex;
    void insertBPTree(string tablename, BPTree* bptree);
    BPTree* getBPTree(string tableName);
};