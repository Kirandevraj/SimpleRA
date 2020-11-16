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
    if (tokenizedQuery.size() != 4 )
    {
        cout << "SYNTAX ERROR!" << endl;
        return false;
    }
    parsedQuery.queryType = ALTER;

    // cout << tokenizedQuery[2] << endl;

    parsedQuery.bulkinsertRelationName = tokenizedQuery[1];
    parsedQuery.insertintoRelationName = tokenizedQuery[3];
    // values_len tokenizedQuery.size() - 4;

    return true;
}

bool semanticParseALTER()
{
    logger.log("semanticParseINSERT");
    if (!tableCatalogue.isTable(parsedQuery.insertintoRelationName))
    {
        cout << "Relation does not exists!" << endl;
        return false;
    }
    return true;
}

void executeALTER()
{
    // logger.log("executeINSERT");
    // Table *table1 = new Table(parsedQuery.bulkinsertRelationName);
    // Table* table2 = tableCatalogue.getTable(parsedQuery.insertintoRelationName);
    // // for (int i = 3; i < tokenizedQuery.size(); i++){
    // //     cout << tokenizedQuery[i] << endl;
    // //     //to implement insert
    // // }
    // if(table1->load()){
    //     table2.insertRows(table1)
    // }

    return;
}