#include "global.h"

void TableCatalogue::insertTable(Table* table)
{
    logger.log("TableCatalogue::~insertTable"); 
    this->tables[table->tableName] = table;
}
void TableCatalogue::deleteTable(string tableName)
{
    logger.log("TableCatalogue::deleteTable"); 
    this->tables[tableName]->unload();
    delete this->tables[tableName];
    this->tables.erase(tableName);
}
Table* TableCatalogue::getTable(string tableName)
{
    logger.log("TableCatalogue::getTable"); 
    Table *table = this->tables[tableName];
    return table;
}
bool TableCatalogue::isTable(string tableName)
{
    logger.log("TableCatalogue::isTable"); 
    if (this->tables.count(tableName))
        return true;
    return false;
}

bool TableCatalogue::isColumnFromTable(string columnName, string tableName)
{
    logger.log("TableCatalogue::isColumnFromTable"); 
    if (this->isTable(tableName))
    {
        Table* table = this->getTable(tableName);
        if (table->isColumn(columnName))
            return true;
    }
    return false;
}

void TableCatalogue::print()
{
    logger.log("TableCatalogue::print"); 
    cout << "\nRELATIONS" << endl;

    int rowCount = 0;
    for (auto rel : this->tables)
    {
        cout << rel.first << endl;
        rowCount++;
    }
    printRowCount(rowCount);
}

TableCatalogue::~TableCatalogue(){
    logger.log("TableCatalogue::~TableCatalogue"); 
    for(auto table: this->tables){
        table.second->unload();
        delete table.second;
    }
}

void MatrixCatalogue::insertTable(Matrix* table)
{
    logger.log("TableCatalogue::~insertTable"); 
    this->tables[table->tableName] = table;
}
void MatrixCatalogue::deleteTable(string tableName)
{
    logger.log("MatrixCatalogue::deleteMatrix"); 
    this->tables[tableName]->unload();
    delete this->tables[tableName];
    this->tables.erase(tableName);
}
Matrix* MatrixCatalogue::getTable(string tableName)
{
    logger.log("MatrixCatalogue::getMatrix"); 
    Matrix *table = this->tables[tableName];
    return table;
}
bool MatrixCatalogue::isTable(string tableName)
{
    logger.log("TableCatalogue::isTable"); 
    if (this->tables.count(tableName))
        return true;
    return false;
}

bool MatrixCatalogue::isColumnFromTable(string columnName, string tableName)
{
    logger.log("TableCatalogue::isColumnFromTable"); 
    if (this->isTable(tableName))
    {
        Matrix* table = this->getTable(tableName);
        if (table->isColumn(columnName))
            return true;
    }
    return false;
}

void MatrixCatalogue::print()
{
    logger.log("TableCatalogue::print"); 
    cout << "\nRELATIONS" << endl;

    int rowCount = 0;
    for (auto rel : this->tables)
    {
        cout << rel.first << endl;
        rowCount++;
    }
    printRowCount(rowCount);
}

MatrixCatalogue::~MatrixCatalogue(){
    logger.log("TableCatalogue::~TableCatalogue"); 
    for(auto table: this->tables){
        table.second->unload();
        delete table.second;
    }
}

void HashIndexCatalogue::insertHash(string tableName, HashMapTable* hashmaptable)
{
    logger.log("hashCatalogue::~insertTable"); 
    this->hashindex[tableName] = hashmaptable;
}

HashMapTable* HashIndexCatalogue::getHash(string tableName)
{
    logger.log("HASHCatalogue::getTable"); 
    HashMapTable *hashmaptable = this->hashindex[tableName];
    return hashmaptable;
}


void BPtreeIndexCatalogue::insertBPTree(string tableName, BPTree* bptree)
{
    logger.log("hashCatalogue::~insertTable"); 
    this->bptreeindex[tableName] = bptree;
}

BPTree* BPtreeIndexCatalogue::getBPTree(string tableName)
{
    logger.log("BPTreeCatalogue::getTable"); 
    BPTree *bptree = this->bptreeindex[tableName];
    return bptree;
}
