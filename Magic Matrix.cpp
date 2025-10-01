#include<iostream>
#include<string>
#include<cstdlib>
#include<regex>
#include<iomanip>

void PrintMatrix(int matrix[3][3]);
void PrintMatrixSimple(int matrix[3][3]);
bool CheckForMagicMatrix(int matrix[3][3]);

using namespace std;

int main()
{    
    while (true)
    {
        system("CLS");        
        cout << "Check for Magic Matrix" << endl;
        cout << "-------------------" << endl;

        cout << "[1] Do you want to see an example of a Magic Matrix?\n[2] Check your own? \n[1/2]: ";
        int choice;
        cin >> choice;
        while (choice != 1 && choice != 2)
        {
            cout << "Error! Number wasn't in a correct format." << endl;
            cout << "[1] Do you want to see an example of a Magic Matrix?\n[2] Check your own? \n[1/2]: ";
            cin >> choice;
        }

        if (choice == 1)
        {
            int ExampleOneMatrix[3][3] = { {8,1,6}, {3,5,7}, {4,9,2} };
            int ExampleTwoMatrix[3][3] = { {6,1,8}, {7,5,3}, {2,9,4} };
            int ExampleThreeMatrix[3][3] = { {4,9,2}, {3,5,7}, {8,1,6} };
            system("CLS");
            PrintMatrixSimple(ExampleOneMatrix);            
            PrintMatrixSimple(ExampleTwoMatrix);
            PrintMatrixSimple(ExampleThreeMatrix);  
            
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            continue;
        }
        //If choice == 2
        system("CLS");
        //Taking Input of the Matrix
        cout << "Square Matrix[3, 3]" << endl;
       
        int const Length = 3;
        int Matrix[Length][Length];
        for (int i = 0; i < Length; i++)
        {
            for (int j = 0; j < Length; j++)
            {
                cout << "Input a number in Matrix[" << i << "," << j << "]: ";
                cin >> Matrix[i][j]; 
                while (!Matrix[i][j] )
                {                    
                    cout << "Error! Number wasn't in a correct format." << endl;                    
                    cout << "Input a number in Matrix[" << i << "," << j << "] AGAIN: " << endl;
                    cin >> Matrix[i][j]; 
                }
            }
        }
        bool IsMagicMatrix = CheckForMagicMatrix(Matrix);    
        system("CLS");    
        PrintMatrixSimple(Matrix);
        /*Print answer*/
        if (IsMagicMatrix) cout << "This Matrix is a Magic Matrix." << endl;
        else cout << "This Matrix is \033[31mNot\033[0m a Magic Matrix."<< endl;

        cout << "\nPress any key to continue...";
        cin.ignore();
        cin.get();
    }
}

void PrintMatrix(int matrix[3][3])
{
    // Print title and separator
    
    cout << "Magic Matrix" << endl;
    for (int i = 0; i < 19; i++) cout << '-';
    cout << endl;

    // Calculate column widths for proper alignment
    int rows = 3;
    int const columns = 3;
    int columnWidths[columns];

    // Find the maximum width needed for each column
    for (int j = 0; j < columns; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            int digitCount = (std::to_string(matrix[i][j])).length();
            if (digitCount > columnWidths[j])
                columnWidths[j] = digitCount;
        }
        // Minimum width of 2 for better appearance
        if (columnWidths[j] < 2 ) columnWidths[j] = 2;
        //columnWidths[j] = Math.Max(columnWidths[j], 2);
    }
    
    // Print top border
    cout <<"┌";
    for (int j = 0; j < columns; j++)
    {
        cout << string(columnWidths[j] + 2, '-'); // '─' // '\u2013'
        if (j < columns - 1)
            cout << "┬";
    }
    cout << "┐" << endl;

    // Print matrix with proper formatting
    for (int i = 0; i < rows; i++)
    {
        cout << "│" << endl;
        for (int j = 0; j < columns; j++)
        {
            string value = std::to_string(matrix[i][j]);
            int padding = columnWidths[j] - value.length();
            cout << " " << value << new string(' ', padding) << " ";
            if (j < columns - 1)
                cout << "│";
        }
        cout << "│" << endl; 

        // Print separator between rows (except after last row)
        if (i < rows - 1)
        {
            cout << "├";
            for (int j = 0; j < columns; j++)
            {
                cout << string(columnWidths[j] + 2, '-'); // '─' // '\u2013'
                if (j < columns - 1)
                    cout << "┼";
            }
            cout << "┤" << endl;
        }
    }

    // Print bottom border
    cout << "└";
    for (int j = 0; j < columns; j++)
    {
        cout << string(columnWidths[j] + 2, '-'); // '─' // '\u2013'
        if (j < columns - 1)
            cout << "┴";
    }
    cout << "┘" << endl;

    cout << endl;    
}
void PrintMatrixSimple(int matrix[3][3])
{    
    cout << "Magic Matrix" << endl;
    cout << string(19, '-') << endl << endl;

    int Length = 3;

    // Calculate maximum width needed for alignment
    int maxWidth = 0;
    for (int i = 0; i < Length; i++)
    {
        for (int j = 0; j < Length; j++)
        {
            int width = (std::to_string(matrix[i][j])).length();
            if (width > maxWidth)
                maxWidth = width;
        }
    }

    // Print matrix with consistent spacing    
    for (int i = 0; i < Length; i++)
    {
        cout << "|";
        for (int j = 0; j < Length; j++)
        {
            string value = std::to_string(matrix[i][j]);
            cout << " " << setw(maxWidth) << value << " ";
        }
        cout << "|" << endl;
    }
    cout << endl;
}

bool CheckForMagicMatrix(int matrix[3][3])
{
    //Checking for the two diagonals            
    int MainDiagonalSum = 0;
    int SecondDiagonalSum = 0;
    int Length = 3;
    for (int i = Length - 1; i >= 0; i--)
    {
        MainDiagonalSum += matrix[i][i];
        SecondDiagonalSum += matrix[i][Length - 1 - i];
    }
    if (MainDiagonalSum != SecondDiagonalSum) return false;

    //Checking for the rows and columns
    for (int i = 0; i < Length; i++)
    {
        int RowSum = 0;
        int ColumnSum = 0;
        for (int j = 0; j < Length; j++)
        {
            RowSum += matrix[i][j];
            ColumnSum += matrix[j][i];
        }
        if (RowSum != MainDiagonalSum || ColumnSum != MainDiagonalSum) return false;
    }
    return true;
}