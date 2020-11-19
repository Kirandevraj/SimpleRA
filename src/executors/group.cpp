#include "global.h"
/**
 * @brief 
 * SYNTAX: LOAD relation_name
 * SYNTAX: LOAD MATRIX relation_name
 */
bool syntacticParseGROUP()
{
    // T1 <- GROUP BY Sex FROM EMPLOYEE RETURN SUM(Salary)
    logger.log("syntacticParseGROUP");
    cout << tokenizedQuery.size();
    if (tokenizedQuery.size() != 9 )
    {
        cout << "SYNTAX ERROR!" << endl;
        return false;
    }
    parsedQuery.queryType = GROUP;

    // cout << tokenizedQuery[2] << endl;

    parsedQuery.groupResultRelationName = tokenizedQuery[0];

    parsedQuery.groupRelationName = tokenizedQuery[6];
    parsedQuery.groupbyColumnName = tokenizedQuery[4];
    // parsedQuery.grouponColumnName = tokenizedQuery[8];

    cout << parsedQuery.grouponColumnName << endl;
    string word;

    stringstream s(tokenizedQuery[8]);
    if(getline(s, word, '(')){
        parsedQuery.groupoperation = word;
    }
    if(getline(s, word, ')')){
        parsedQuery.grouponColumnName = word;
    }

    cout << "Operation: " << parsedQuery.groupoperation << endl;
    cout << "ON Column: " << parsedQuery.grouponColumnName << endl;

    // values_len tokenizedQuery.size() - 4;

    return true;
}

bool semanticParseGROUP()
{
    logger.log("semanticParseINSERT");
    if (!tableCatalogue.isTable(parsedQuery.groupRelationName))
    {
        cout << "Relation does not exists!" << endl;
        return false;
    }
    return true;
}

void executeGROUP()
{
    logger.log("executeGROUP");

    Table table1 = *(tableCatalogue.getTable(parsedQuery.groupRelationName));
    int c1 = table1.getColumnIndex(parsedQuery.groupbyColumnName);
    int c2 = table1.getColumnIndex(parsedQuery.grouponColumnName);

    vector<string> columns;

    columns.emplace_back(parsedQuery.groupbyColumnName);
    columns.emplace_back(parsedQuery.groupoperation + parsedQuery.grouponColumnName);

    Table *resultantTable = new Table(parsedQuery.groupResultRelationName, columns);


    Cursor cursor1 = table1.getCursor();
    // Cursor cursor2 = table2.getCursor();

    vector<int> row1 = cursor1.getNext();
    vector<int> row2;
    vector<int> resultantRow;
    vector<vector<int>> AllrowsInResultantTable;
    // resultantRow.reserve(resultantTable->columnCount);

    resultantRow.emplace_back(row1[c1]);
    resultantRow.emplace_back(row1[c2]);

    cout << "RRS: " << resultantRow.size() << endl;
    // resultantRow[0] = row1[c1];
    // resultantRow[1] = row1[c2];
    cout << resultantRow[0] << resultantRow[1] << endl;

    // resultantTable->writeRow<int>(resultantRow);

    // row2 = resultantRow;

    row1 = cursor1.getNext();
    // resultantRow.insert(resultantRow.end(), row2.begin(), row2.end());

    cout << "size" << AllrowsInResultantTable.size() << endl;
    AllrowsInResultantTable.emplace_back(resultantRow);
    int flag;
    int count = 0;

    cout << to_string(AllrowsInResultantTable[0][0]);

    while (!row1.empty())
    {
        count++;
        cout << "count: " << count << endl;
        // cursor2 = table2.getCursor();
        // row2 = cursor2.getNext();
        // while (!row2.empty())
        // {
        //     resultantRow = row1;
        //     resultantRow.insert(resultantRow.end(), row2.begin(), row2.end());
        //     resultantTable->writeRow<int>(resultantRow);
        //     row2 = cursor2.getNext();
        // }
        cout << AllrowsInResultantTable.size() << endl;
        flag = 0;
        for(int i =0; i < AllrowsInResultantTable.size(); i++ ){
            cout << "i" << to_string(i) << endl;
            cout << row1[c1] << "column" << endl;
            // cout << << "added" << endl;
            
            if(row1[c1] == AllrowsInResultantTable[i][0]){
                cout << "here" << endl;
                if(parsedQuery.groupoperation == "MAX"){
                    cout << "here1" << endl;
                    if(row1[c2] > AllrowsInResultantTable[i][1]){
                        AllrowsInResultantTable[i][1] = row1[c2];
                    }
                }
                if(parsedQuery.groupoperation == "MIN"){
                    cout << "here2" << endl;
                    if(row1[c2] < AllrowsInResultantTable[i][1]){
                        AllrowsInResultantTable[i][1] = row1[c2];
                    }
                }
                if(parsedQuery.groupoperation == "SUM"){
                    cout << "here3" << endl;
                    AllrowsInResultantTable[i][1] += row1[c2];
                }
                flag = 1;
            }
        }
        if (flag == 0){
            resultantRow[0] = row1[c1];
            resultantRow[1] = row1[c2];
            AllrowsInResultantTable.emplace_back(resultantRow);
        }
        row1 = cursor1.getNext();
    }
    for( int i = 0; i< AllrowsInResultantTable.size(); i++){
        row2 = AllrowsInResultantTable[i];
        resultantTable->writeRow<int>(row2);
    }
    resultantTable->blockify();
    tableCatalogue.insertTable(resultantTable);

    return;
}