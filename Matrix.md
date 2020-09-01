# SimpleRA

## MATRIX TRANSPOSE

1. A matrix object is created to operate on matrix files
2. A matrixCatalogue is created to hold the list of matrix files loaded.

The flow of the Matrix Transpose operation is shown in the diagram:

![Flow](flow.png?raw=true "MATRIX TRANSPOSE")

##Steps:

1. The size of a row may not fit into a block, hence the matrix is divided into K X K small matrix along row and columns into a grid of blocks each holding a piece of the matrix.
2. Each of these small blocks are loaded into memory and transposed individually.
3. Note that the entire matrix is not transposed yet. This can be achieved by transposing the grid of blocks altogether. This is nothing but renaming the grid 2_3 to 3_2.
4. The entire grid of blocks is accumulated together in the same way they are splitted and stored in a matrix file.
