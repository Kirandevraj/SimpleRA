#include "global.h"
/**
 * @brief 
 * SYNTAX: LOAD relation_name
 * SYNTAX: LOAD MATRIX relation_name
 */
bool syntacticParseALTER()
{
    logger.log("syntacticParseALTER");
    // cout << tokenizedQuery.size();
    if (tokenizedQuery.size() != 6 || tokenizedQuery[1] != "TABLE" || tokenizedQuery[4] != "COLUMN" )
    {
        cout << "SYNTAX ERROR!" << endl;
        return false;
    }
    parsedQuery.queryType = ALTER;

    // cout << tokenizedQuery[2] << endl;

    parsedQuery.alterRelationName = tokenizedQuery[2];
    parsedQuery.altertask = tokenizedQuery[3];
    parsedQuery.alterColumn = tokenizedQuery[5];

    cout << parsedQuery.alterRelationName << endl;
    cout << parsedQuery.altertask << endl;
    cout << parsedQuery.alterColumn << endl;
    
    // values_len tokenizedQuery.size() - 4;

    return true;
}

bool semanticParseALTER()
{
    logger.log("semanticParseINSERT");
    if (!tableCatalogue.isTable(parsedQuery.alterRelationName))
    {
        cout << "Relation does not exists!" << endl;
        return false;
    }
    return true;
}

void executeALTER()
{
    logger.log("executeALTER");
    Table* table = tableCatalogue.getTable(parsedQuery.alterRelationName);
    vector<int> row;
    vector<vector<int>> rows;

    if(parsedQuery.altertask == "INSERT"){

        // table->columns[table->columnCount] = parsedQuery.alterColumn;
        // table->columnCount++;

        vector<int> row(table->columnCount+1, 0);
        vector<vector<int>> rowsInPage(table->maxRowsPerBlock, row);

        cout << "columnCount" << table->columnCount << endl;
        for (int i =0; i < table->columnCount; i++){
            cout << "columns:" << table->columns[i] << endl;
        }
        cout << "blockCount" << table->blockCount << endl;
        cout << "rowsperblock" << table->maxRowsPerBlock << endl;
        int pageCounter = 0;
        int newblockcounter = 0;

        Cursor cursor(table->tableName, 0);
        vector<int> oldrow;
        vector<int> newrow;

        unordered_set<int> dummy;
        dummy.clear();
        table->distinctValuesInColumns.assign(table->columnCount+1, dummy);
        table->distinctValuesPerColumnCount.assign(table->columnCount+1, 0);

        for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
        {
            // cout << "rowCounter:" << rowCounter << endl;
            oldrow = cursor.getNext();
            oldrow.emplace_back(0);
            // oldrow[table->columnCount] = 0;
            // for(int k=0; k < table->columnCount; k++){
            //     row[k] = oldrow[k];
            // }
            // row[table->columnCount] == 0;
            // cout << "here" << endl;
            rowsInPage[pageCounter] = oldrow;
            pageCounter++;
            // cout << "here" << endl;
            if (pageCounter == table->maxRowsPerBlock)
            {
                cout << "buffering" << endl;
                table->columnCount++;
                bufferManager.writePage(table->tableName, newblockcounter, rowsInPage, pageCounter);
                table->columnCount--;
                // cout << "here" << endl;
                table->rowsPerBlockCount.emplace_back(pageCounter);
                pageCounter = 0;
                newblockcounter++;
            }
            // table->updateStatistics(oldrow);
        }
        if (pageCounter)
        {
            cout << "end buff" << endl;
            table->columnCount++;
            bufferManager.writePage(table->tableName, newblockcounter, rowsInPage, pageCounter);
            table->columnCount--;
            table->rowsPerBlockCount.emplace_back(pageCounter);
            pageCounter = 0;
        } 

        table->columns.emplace_back(parsedQuery.alterColumn);
        table->columnCount++;
        cout << "columns:" << table->columnCount << endl;
        table->print();
        }
    else if(parsedQuery.altertask == "DELETE"){

        int columnInd;
        columnInd = table->getColumnIndex(parsedQuery.alterColumn);
        vector<int> row(table->columnCount-1, 0);
        vector<vector<int>> rowsInPage(table->maxRowsPerBlock, row);

        cout << "columnCount" << table->columnCount << endl;
        for (int i =0; i < table->columnCount; i++){
            cout << "columns:" << table->columns[i] << endl;
        }
        cout << "blockCount" << table->blockCount << endl;
        cout << "rowsperblock" << table->maxRowsPerBlock << endl;
        int pageCounter = 0;
        int newblockcounter = 0;

        Cursor cursor(table->tableName, 0);
        vector<int> oldrow;
        vector<int> newrow;

        // unordered_set<int> dummy;
        // dummy.clear();
        // table->distinctValuesInColumns.assign(table->columnCount+1, dummy);
        // table->distinctValuesPerColumnCount.assign(table->columnCount+1, 0);

        cout << "Index under removal: " << columnInd << endl;
        int flag;

        for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
        {
            cout << "deleting" << endl;
            // cout << "rowCounter:" << rowCounter << endl;
            oldrow = cursor.getNext();

            cout << "cursor" << endl;
            // oldrow.emplace_back(0);
            flag = 0;
            for(int k=0; k < table->columnCount; k++){
                if (k == columnInd)
                {
                    flag = 1;
                }
                else
                {
                    row[k-flag] = oldrow[k];
                    cout << k << " : " << flag << " ; " << row[k-flag];
                }
                cout << oldrow[k] << endl;
            }
            // row[table->columnCount] == 0;
            cout << "here" << endl;
            rowsInPage[pageCounter] = row;
            pageCounter++;
            // cout << "here" << endl;
            if (pageCounter == table->maxRowsPerBlock)
            {
                cout << "buffering" << endl;
                table->columnCount--;
                bufferManager.writePage(table->tableName, newblockcounter, rowsInPage, pageCounter);
                table->columnCount++;
                // cout << "here" << endl;
                table->rowsPerBlockCount.emplace_back(pageCounter);
                pageCounter = 0;
                newblockcounter++;
            }
            // table->updateStatistics(oldrow);
        }
        if (pageCounter)
        {
            cout << "end buff" << endl;
            table->columnCount--;
            bufferManager.writePage(table->tableName, newblockcounter, rowsInPage, pageCounter);
            table->columnCount++;
            table->rowsPerBlockCount.emplace_back(pageCounter);
            pageCounter = 0;
        } 

        table->columns.erase(table->columns.begin() + columnInd);
        table->columnCount--;
        cout << "columns:" << table->columnCount << endl;
        table->print();
        }
    }
    // string bulkfilename = "";
    // bulkfilename = "../data/" + parsedQuery.bulkinsertRelationName + ".csv";
    // ifstream fin(bulkfilename, ios::in);
    // Table* table = tableCatalogue.getTable(parsedQuery.insertintoRelationName);
    // string line, word;
    // vector<int> row(table->columnCount, 0);
    // vector<vector<int>> rowsInPage(table->maxRowsPerBlock, row);
    // int pageCounter = 0;
    // unordered_set<int> dummy;
    // dummy.clear();
    // table->distinctValuesInColumns.assign(table->columnCount, dummy);
    // table->distinctValuesPerColumnCount.assign(table->columnCount, 0);
    // getline(fin, line);

    // cout << table->rowCount << endl;
    // cout << table->blockCount << endl;
    // table->blockCount++;

    // while (getline(fin, line))
    // {
    //     cout << line << endl;
    //     stringstream s(line);
    //     for (int columnCounter = 0; columnCounter < table->columnCount; columnCounter++)
    //     {
    //         if (!getline(s, word, ',')){
    //             cout << "Error in bulk file" << endl;
    //             return;
    //         }
    //         row[columnCounter] = stoi(word);
    //         // cout << stoi(word) << endl;
    //         rowsInPage[pageCounter][columnCounter] = row[columnCounter];
    //     }
    //     cout << "checking" << endl;
    //     pageCounter++;
    //     table->updateStatistics(row);
    //     if (pageCounter == table->maxRowsPerBlock)
    //     {
    //         cout << "buffering" << endl;
    //         bufferManager.writePage(table->tableName, table->blockCount, rowsInPage, pageCounter);
    //         table->blockCount++;
    //         table->rowsPerBlockCount.emplace_back(pageCounter);
    //         pageCounter = 0;
    //     }
    // }
    // if (pageCounter)
    // {
    //     bufferManager.writePage(table->tableName, table->blockCount, rowsInPage, pageCounter);
    //     table->blockCount++;
    //     table->rowsPerBlockCount.emplace_back(pageCounter);
    //     pageCounter = 0;
    // }
    // // this->distinctValuesInColumns.clear();
    // cout << "Row Count" << table->rowCount << endl;

    // return;
