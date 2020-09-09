#include "global.h"
/**
 * @brief Construct a new Table:: Table object
 *
 */
Matrix::Matrix()
{
    logger.log("Matrix::Matrix");
}

/**
 * @brief Construct a new Table:: Table object used in the case where the data
 * file is available and LOAD command has been called. This command should be
 * followed by calling the load function;
 *
 * @param tableName 
 */
Matrix::Matrix(string tableName)
{
    logger.log("Table::Table");
    this->sourceFileName = "../data/" + tableName + ".csv";
    this->tableName = tableName;
}

/**
 * @brief Construct a new Table:: Table object used when an assignment command
 * is encountered. To create the table object both the table name and the
 * columns the table holds should be specified.
 *
 * @param tableName 
 * @param columns 
 */
Matrix::Matrix(string tableName, vector<string> columns)
{
    logger.log("Table::Table");
    this->sourceFileName = "../data/temp/" + tableName + ".csv";
    this->tableName = tableName;
    this->columns = columns;
    this->columnCount = columns.size();
    //this->maxRowsPerBlock = (uint)((BLOCK_SIZE * 1000) / (32 * columnCount));
    this->maxRowsPerBlock = 1;
    this->maxMatrixCuts = ceil(columnCount/5);
    this->writeRow<string>(columns);
}

/**
 * @brief The load function is used when the LOAD command is encountered. It
 * reads data from the source file, splits it into blocks and updates table
 * statistics.
 *
 * @return true if the table has been successfully loaded 
 * @return false if an error occurred 
 */
bool Matrix::load()
{
    logger.log("Table::load");
    fstream fin(this->sourceFileName, ios::in);
    string line;
    if (getline(fin, line))
    {
        fin.close();
        if (this->extractColumnNames(line))
            if (this->blockify())
                return true;
    }
    fin.close();
    return false;
}

/**
 * @brief Function extracts column names from the header line of the .csv data
 * file. 
 *
 * @param line 
 * @return true if column names successfully extracted (i.e. no column name
 * repeats)
 * @return false otherwise
 */
bool Matrix::extractColumnNames(string firstLine)
{
    logger.log("Table::extractColumnNames");
    unordered_set<string> columnNames;
    string word;
    stringstream s(firstLine);
    while (getline(s, word, ','))
    {
        word.erase(std::remove_if(word.begin(), word.end(), ::isspace), word.end());
        if (columnNames.count(word))
            return false;
        columnNames.insert(word);
        this->columns.emplace_back(word);
    }
    this->columnCount = this->columns.size();
    //this->maxRowsPerBlock = (uint)((BLOCK_SIZE * 1000) / (32 * this->columnCount));
    this->maxRowsPerBlock = 1;
    return true;
}

/**
 * @brief This function splits all the rows and stores them in multiple files of
 * one block size. 
 *
 * @return true if successfully blockified
 * @return false otherwise
 */
bool Matrix::blockify()
{
    logger.log("Table::blockify");
    ifstream fin(this->sourceFileName, ios::in);
    string line, word;
    vector<int> row(5, 0);
    vector<vector<int>> rowsInPage(1, row);
    int pageCounter = 0;
    int columnpageCounter = 0;
    int columnmodCounter = 0;
    unordered_set<int> dummy;
    dummy.clear();
    this->distinctValuesInColumns.assign(this->columnCount, dummy);
    this->distinctValuesPerColumnCount.assign(this->columnCount, 0);
    // getline(fin, line);
    while (getline(fin, line))
    {

        stringstream s(line);
        for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
        {

            columnmodCounter = columnCounter % 5;
            if (columnCounter%5 == 0 and columnCounter != 0)
                columnpageCounter++;


            if (!getline(s, word, ','))
                return false;
            row[columnmodCounter] = stoi(word);
            rowsInPage[pageCounter][columnmodCounter] = row[columnmodCounter];
            if (columnmodCounter == 4)
            {
                bufferManager.writePage(this->tableName, this->blockCount, columnpageCounter, rowsInPage, 1);
                pageCounter = 0;
                // this->columnsPerBlockCount.emplace_back(columnmodCounter)
            }
        }
        columnpageCounter = 0;
        this->blockCount++;
    }

    this->scopeCount = columnpageCounter;
    bufferManager.mergePages(this->tableName, this->blockCount, this->columnCount);
    logger.log("returning");
    // if (this->rowCount == 0)
    //     return false;
    // this->distinctValuesInColumns.clear();
    return true;
}

/**
 * @brief Given a row of values, this function will update the statistics it
 * stores i.e. it updates the number of rows that are present in the column and
 * the number of distinct values present in each column. These statistics are to
 * be used during optimisation.
 *
 * @param row 
 */
void Matrix::updateStatistics(vector<int> row)
{
    this->rowCount++;
    for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
    {
        if (!this->distinctValuesInColumns[columnCounter].count(row[columnCounter]))
        {
            this->distinctValuesInColumns[columnCounter].insert(row[columnCounter]);
            this->distinctValuesPerColumnCount[columnCounter]++;
        }
    }
}

/**
 * @brief Checks if the given column is present in this table.
 *
 * @param columnName 
 * @return true 
 * @return false 
 */
bool Matrix::isColumn(string columnName)
{
    logger.log("Table::isColumn");
    for (auto col : this->columns)
    {
        if (col == columnName)
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief Renames the column indicated by fromColumnName to toColumnName. It is
 * assumed that checks such as the existence of fromColumnName and the non prior
 * existence of toColumnName are done.
 *
 * @param fromColumnName 
 * @param toColumnName 
 */
void Matrix::renameColumn(string fromColumnName, string toColumnName)
{
    logger.log("Table::renameColumn");
    for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
    {
        if (columns[columnCounter] == fromColumnName)
        {
            columns[columnCounter] = toColumnName;
            break;
        }
    }
    return;
}

/**
 * @brief Function prints the first few rows of the table. If the table contains
 * more rows than PRINT_COUNT, exactly PRINT_COUNT rows are printed, else all
 * the rows are printed.
 *
 */
void Matrix::print()
{
    logger.log("Table::print");
    uint count = min((long long)PRINT_COUNT, this->rowCount);

    //print headings
    this->writeRow(this->columns, cout);

    Cursor cursor(this->tableName, 0);
    vector<int> row;
    for (int rowCounter = 0; rowCounter < count; rowCounter++)
    {
        row = cursor.getNext();
        this->writeRow(row, cout);
    }
    printRowCount(this->rowCount);
}



/**
 * @brief This function returns one row of the table using the cursor object. It
 * returns an empty row is all rows have been read.
 *
 * @param cursor 
 * @return vector<int> 
 */
void Matrix::getNextPage(Cursor *cursor)
{
    logger.log("Table::getNext");

        if (cursor->pageIndex < this->blockCount - 1)
        {
            cursor->nextPage(cursor->pageIndex+1);
        }
}



/**
 * @brief called when EXPORT command is invoked to move source file to "data"
 * folder.
 *
 */
// void Matrix::makePermanent()
// {
//     logger.log("Table::makePermanent");
//     if(!this->isPermanent())
//         bufferManager.deleteFile(this->sourceFileName);
//     string newSourceFile = "../data/" + this->tableName + ".csv";
//     ofstream fout(newSourceFile, ios::out);

//     //print headings
//     this->writeRow(this->columns, fout);

//     Cursor cursor(this->tableName, 0);
//     vector<int> row;
//     for (int rowCounter = 0; rowCounter < this->rowCount; rowCounter++)
//     {
//         row = cursor.getNext();
//         this->writeRow(row, fout);
//     }
//     fout.close();
// }

/**
 * @brief Function to check if table is already exported
 *
 * @return true if exported
 * @return false otherwise
 */
bool Matrix::isPermanent()
{
    logger.log("Table::isPermanent");
    if (this->sourceFileName == "../data/" + this->tableName + ".csv")
    return true;
    return false;
}

/**
 * @brief The unload function removes the table from the database by deleting
 * all temporary files created as part of this table
 *
 */
void Matrix::unload(){
    logger.log("Table::~unload");
    for (int pageCounter = 0; pageCounter < this->blockCount; pageCounter++)
        bufferManager.deleteFile(this->tableName, pageCounter);
    if (!isPermanent())
        bufferManager.deleteFile(this->sourceFileName);
}

/**
 * @brief Function that returns a cursor that reads rows from this table
 * 
 * @return Cursor 
 */
Cursor Matrix::getCursor()
{
    logger.log("Table::getCursor");
    Cursor cursor(this->tableName, 0);
    return cursor;
}
/**
 * @brief Function that returns the index of column indicated by columnName
 * 
 * @param columnName 
 * @return int 
 */
int Matrix::getColumnIndex(string columnName)
{
    logger.log("Table::getColumnIndex");
    for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
    {
        if (this->columns[columnCounter] == columnName)
            return columnCounter;
    }
}

bool Matrix::transpose()
{
    logger.log("TRANSPOSE");
    vector<int> row(5,0);
    vector<vector<int>> rowsInPage(5, row);
    vector<int> rowT(5,0);
    vector<vector<int>> transposed(5, rowT);
    this->scopeCount = 2;
    string tableName = this->tableName + "_transposed" + "_Final";
    for(int i=0; i < this->scopeCount; i++){
        for (int j=0; j < this->scopeCount; j++){
            rowsInPage = bufferManager.getMatrix(this->tableName, i, j);
            logger.log("trans: " + to_string(i) + " : " + to_string(j) );
            for (int itemi = 0; itemi < 5; itemi++){
                for (int itemj = 0; itemj < 5; itemj++){
                    rowT[itemj] = rowsInPage[itemj][itemi];
                    logger.log(to_string(rowsInPage[itemj][itemi]));
                }
                transposed[itemi] = rowT;
            }
            bufferManager.writePage(tableName, j, i, transposed, 5);
        }
    }
    
    return true;
}

void Matrix::makePermanent()
{
    logger.log("Making Permanent");
    logger.log("Table::makePermanent");
    if(!this->isPermanent())
        bufferManager.deleteFile(this->sourceFileName);
    string newSourceFile = "../data/" + this->tableName + ".csv";

    int rowCount = this->scopeCount * 5;
    int columnCount = this->scopeCount * 5;
    vector<int> row(5,0);
    vector<vector<int>> rowsInPage(5, row);
    vector<int> fullrow(columnCount,0);
    vector<vector<int>> permanent(rowCount, fullrow);
    vector<int> exporting(columnCount,0);
    tableName = this->tableName + "_transposed";
    for(int i=0; i < this->scopeCount; i++){
        for (int j=0; j < this->scopeCount; j++){
            rowsInPage = bufferManager.getMatrix(this->tableName, i, j);
            logger.log("loading: " + to_string(i) + " : " + to_string(j));

            for (int itemi = 0; itemi < 5; itemi++){
                for (int itemj = 0; itemj < 5; itemj++){
                    // rowT[itemj] = rowsInPage[itemj][itemi];
                    // logger.log(to_string(rowsInPage[itemj][itemi]));
                    int x_pos = (i*5) + itemi;
                    int y_pos = (j*5) + itemj;
                    fullrow[y_pos] = rowsInPage[itemi][itemj];
                    logger.log(to_string(rowsInPage[itemi][itemj]));
                    permanent[x_pos][y_pos] = fullrow[y_pos];
                }
            }
        }
    }

    logger.log("Table::printRow");
    ofstream fout(newSourceFile, ios::out);
    for(int i=0; i < rowCount; i++){
        exporting = permanent[i];
        for (int columnCounter = 0; columnCounter < exporting.size(); columnCounter++)
        {
            if (columnCounter != 0)
                fout << ", ";
            fout << exporting[columnCounter];
        }
        fout << endl;
    }
    fout.close();
    return;
}