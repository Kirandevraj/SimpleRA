#include "global.h"
/**
 * @brief 
 * SYNTAX: LOAD relation_name
 * SYNTAX: LOAD MATRIX relation_name
 */
bool syntacticParseBULKINSERT()
{
    logger.log("syntacticParseINSERT");
    // cout << tokenizedQuery.size();
    // cout << tokenizedQuery.size() << endl;
    if (tokenizedQuery.size() != 4 )
    {
        cout << "SYNTAX ERROR!" << endl;
        return false;
    }
    parsedQuery.queryType = BULKINSERT;

    // cout << tokenizedQuery[2] << endl;

    parsedQuery.bulkinsertRelationName = tokenizedQuery[1];
    parsedQuery.insertintoRelationName = tokenizedQuery[3];
    // values_len tokenizedQuery.size() - 4;

    return true;
}

bool semanticParseBULKINSERT()
{
    logger.log("semanticParseINSERT");
    if (!tableCatalogue.isTable(parsedQuery.insertintoRelationName))
    {
        cout << "Relation does not exists!" << endl;
        return false;
    }
    return true;
}

void executeBULKINSERT()
{
    logger.log("executeBULKINSERT");
    string bulkfilename = "";
    bulkfilename = "../data/" + parsedQuery.bulkinsertRelationName + ".csv";
    ifstream fin(bulkfilename, ios::in);
    Table* table = tableCatalogue.getTable(parsedQuery.insertintoRelationName);
    string line, word;
    vector<int> row(table->columnCount, 0);
    vector<vector<int>> rowsInPage(table->maxRowsPerBlock, row);
    int pageCounter = 0;
    unordered_set<int> dummy;
    dummy.clear();
    table->distinctValuesInColumns.assign(table->columnCount, dummy);
    table->distinctValuesPerColumnCount.assign(table->columnCount, 0);
    getline(fin, line);
    int insertingrowscount = 0;
    cout << table->rowCount << endl;
    cout << table->blockCount << endl;
    table->blockCount++;

    while (getline(fin, line))
    {
        cout << line << endl;
        stringstream s(line);
        for (int columnCounter = 0; columnCounter < table->columnCount; columnCounter++)
        {
            if (!getline(s, word, ',')){
                cout << "Error in bulk file" << endl;
                return;
            }
            row[columnCounter] = stoi(word);
            // cout << stoi(word) << endl;
            rowsInPage[pageCounter][columnCounter] = row[columnCounter];
        }
        cout << "checking" << endl;
        pageCounter++;
        insertingrowscount++;
        // table->updateStatistics(row);
        if (pageCounter == table->maxRowsPerBlock)
        {
            cout << "buffering" << endl;
            bufferManager.writePage(table->tableName, table->blockCount-1, rowsInPage, pageCounter);
            table->blockCount++;
            table->rowsPerBlockCount.emplace_back(pageCounter);
            pageCounter = 0;
        }
    }
    if (pageCounter)
    {
        bufferManager.writePage(table->tableName, table->blockCount-1, rowsInPage, pageCounter);
        // table->blockCount++;
        table->rowsPerBlockCount.emplace_back(pageCounter);
        pageCounter = 0;
    }
    // this->distinctValuesInColumns.clear();
    table->rowCount = table->rowCount + insertingrowscount;
    cout << "Row Count" << table->rowCount << endl;
    cout << "bc" << table->blockCount << endl;

    return;

}