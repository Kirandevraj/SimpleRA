#include "global.h"
/**
 * @brief 
 * SYNTAX: INDEX ON column_name FROM relation_name USING indexing_strategy
 * indexing_strategy: ASC | DESC | NOTHING
 */
bool syntacticParseINDEX()
{
    logger.log("syntacticParseINDEX");
    if ((tokenizedQuery.size() != 7 && tokenizedQuery.size() != 9) || tokenizedQuery[1] != "ON" || tokenizedQuery[3] != "FROM" || tokenizedQuery[5] != "USING")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = INDEX;
    parsedQuery.indexColumnName = tokenizedQuery[2];
    parsedQuery.indexRelationName = tokenizedQuery[4];
    string indexingStrategy = tokenizedQuery[6];
    if (indexingStrategy == "BTREE")
    {
        parsedQuery.indexingStrategy = BTREE;
        parsedQuery.varconstraint = stoi(tokenizedQuery[8]);
    }
    else if (indexingStrategy == "HASH")
    {
        parsedQuery.indexingStrategy = HASH;
        parsedQuery.varconstraint = stoi(tokenizedQuery[8]);
    }
    else if (indexingStrategy == "NOTHING")
        parsedQuery.indexingStrategy = NOTHING;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    return true;
}

bool semanticParseINDEX()
{
    logger.log("semanticParseINDEX");
    if (!tableCatalogue.isTable(parsedQuery.indexRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }
    if (!tableCatalogue.isColumnFromTable(parsedQuery.indexColumnName, parsedQuery.indexRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }
    Table* table = tableCatalogue.getTable(parsedQuery.indexRelationName);
    if(table->indexed){
        cout << "SEMANTIC ERROR: Table already indexed" << endl;
        return false;
    }
    return true;
}

void executeINDEX()
{
    logger.log("executeINDEX");
    
    if(parsedQuery.indexingStrategy == HASH){
        int buckets = parsedQuery.varconstraint;
        cout << "HASH IMPLEMENTED" << endl;
        cout << parsedQuery.varconstraint << endl;

        HashMapTable *hashmaptable = new HashMapTable(buckets);
        hashIndexCatalogue.insertHash(parsedQuery.indexRelationName, hashmaptable);

        Table* table = tableCatalogue.getTable(parsedQuery.indexRelationName);
        int pos_index_col;
        Cursor cursor(parsedQuery.indexRelationName, 0);
        vector<int> row;
        table->writeRow(table->columns, cout);
        for (int colCounter = 0; colCounter < table->columnCount; colCounter++)
        {
            // cout << table->columns[colCounter] << endl;
            if (table->columns[colCounter] == parsedQuery.indexColumnName)
                pos_index_col = colCounter;
                table->index_impl = parsedQuery.indexColumnName;
                table->index_type = "HASH";
        }
        for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
        {
            row = cursor.getNext();
            // table->writeRow(row, cout);
            // cout << row[pos_index_col] << endl;
            hashmaptable->Insert(row[pos_index_col],rowCounter+1);
        }
        // printRowCount(table->rowCount);
    }
    else if(parsedQuery.indexingStrategy == BTREE){
        cout << "BPTREE IMPLEMENTED" << endl;
        int fanouts = parsedQuery.varconstraint;
        BPTree *bptree = new BPTree(fanouts);
        bptreeIndexCatalogue.insertBPTree(parsedQuery.indexRelationName, bptree);
        Table* table = tableCatalogue.getTable(parsedQuery.indexRelationName);

        int pos_index_col;
        Cursor cursor(parsedQuery.indexRelationName, 0);
        vector<int> row;
        table->writeRow(table->columns, cout);
        for (int colCounter = 0; colCounter < table->columnCount; colCounter++)
        {
            // cout << table->columns[colCounter] << endl;
            if (table->columns[colCounter] == parsedQuery.indexColumnName)
                pos_index_col = colCounter;
                table->index_impl = parsedQuery.indexColumnName;
                table->index_type = "BPTree";
        }
        for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
        {
            row = cursor.getNext();
            // table->writeRow(row, cout);
            // cout << row[pos_index_col] << endl;
            bptree->insert(row[pos_index_col],rowCounter+1);
        }

    }
    return;
}