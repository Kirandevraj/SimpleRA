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
    cout << tokenizedQuery.size() << endl;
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
    logger.log("executeINSERT");
    Table *table1 = new Table(parsedQuery.bulkinsertRelationName);
    // Table* table2 = tableCatalogue.getTable(parsedQuery.insertintoRelationName);
    // for (int i = 3; i < tokenizedQuery.size(); i++){
    //     cout << tokenizedQuery[i] << endl;
    //     //to implement insert
    // }
    if(table1->load()){
        cout << "here" ;
        // table2->insertRows(table1);
    }

    table1->insertRows(parsedQuery.insertintoRelationName);

    return;
}