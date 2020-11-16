#include "global.h"
/**
 * @brief 
 * SYNTAX: LOAD relation_name
 * SYNTAX: LOAD MATRIX relation_name
 */
bool syntacticParseINSERT()
{
    logger.log("syntacticParseINSERT");
    // cout << tokenizedQuery.size();
    if (tokenizedQuery.size() < 4 )
    {
        cout << "SYNTAX ERROR!" << endl;
        return false;
    }
    parsedQuery.queryType = INSERT;

    cout << tokenizedQuery[2] << endl;

    parsedQuery.insertRelationName = tokenizedQuery[2];

    // values_len tokenizedQuery.size() - 4;

    return true;
}

bool semanticParseINSERT()
{
    logger.log("semanticParseINSERT");
    if (!tableCatalogue.isTable(parsedQuery.insertRelationName))
    {
        cout << "Relation does not exists!" << endl;
        return false;
    }
    return true;
}

void executeINSERT()
{
    logger.log("executeINSERT");
    Table* table = tableCatalogue.getTable(parsedQuery.insertRelationName);
    for (int i = 3; i < tokenizedQuery.size(); i++){
        cout << tokenizedQuery[i] << endl;
        //to implement insert
    }
    return;
}