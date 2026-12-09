#include "TextEditor.h"
using namespace std;


// Name - TextEditor - default constructor
// Desc - Set m_fileName to empty
// Preconditions - None
// Postconditions - Set m_fileName to empty. Creates document (m_editor)
TextEditor::TextEditor(){
    
    //variables
    m_fileName = ' ';
}

// Name - MainMenu
// Desc - Displays options:
//        1. Insert Line, 2. Delete Line, 3. Edit Line, 4. Display Document
//        5. Search Word, 6. Save to File, 7. Load from File, 8. Exit
// Preconditions - None
// Postconditions - Returns valid choice (1-8)
int TextEditor::MainMenu(){

    //variables
    int choice = 0;

    //nested do-while loop
    do{
        do{
            //print statements and input statments
            cout << "--- Simple Text Editor ---" << endl;
            cout << "1. Insert Line" << endl;
            cout << "2. Delete Line" << endl;
            cout << "3. Edit Line" << endl;
            cout << "4. Display Document" << endl;
            cout << "5. Search Word" << endl;
            cout << "6. Save to File" << endl;
            cout << "7. Load from File" << endl;
            cout << "8. Exit" << endl;
            cout << "Enter Your Choice: ";
            cin >> choice;
            cout << '\n' <<endl;

            //switch statments
            switch(choice){
                case 1:
                    //Insert lines if 1
                    InsertLine();
                    break;
                    

                case 2:
                    //Delete Line if 2
                    DeleteLine();
                    break;
                
                case 3:
                    //Edit Line if 3
                    EditLine();
                    break;
                
                case 4:
                    //Displays Document if 4
                    cout << "**Display Document**" << endl;
                    m_editor.DisplayDocument();
                    break;

                case 5:
                    //Searches Document if 5
                    SearchDocument();
                    break;

                case 6:
                    //Save File if 6
                    SaveFile();
                    break;

                case 7:
                    //Loads File if 7
                    LoadFile();
                    break;

                case 8:
                    //Exits if 8
                    cout << "Thank you for using the UMBC Text Editor"<< endl;
                    break;

                default:
                    //everything else
                    cout << "Invalid Input. Try again. \n" << endl;
        }
        }while(choice < 1 || choice > 8);
    }while(choice != 8);
    cout << endl;
    return 0;
}

// Name - GetLineNumber
// Desc - Allows user to choose a specific line number from document.
//        For functions such as DeleteLine and EditLine, the line number must be exact
//            (between 1 and the number of lines in the document)
//        For InsertLine, the line must be between 1 and the number of lines + 1
// Preconditions - Document (m_editor) exists
// Postconditions - Returns line chosen

int TextEditor::GetLineNumber(bool isExact){
    //variables
    int lineNum = -1;

    //returns 1 if there are no lines yet
    if(m_editor.GetLineCount() == 0){
        return 1;
    }

    //runs if you need an EXACT line number (for delete and edit)
    if(isExact){
        do{
            cout << "Enter Line Number: ";
            cin >> lineNum;

            if(lineNum > m_editor.GetLineCount() || lineNum <= 0){
                cout << "Number must be between 1 and " << m_editor.GetLineCount() << endl;
            }
    
        }while(lineNum > m_editor.GetLineCount() || lineNum <= 0);
    }

    //runs if you need a number that can be one more than the end (for insert)
    else{
        do{
            cout << "Enter Line Number: ";
            cin >> lineNum;

            if(lineNum > m_editor.GetLineCount() + 1 || lineNum <= 0){
                cout << "Number must be between 1 and " << m_editor.GetLineCount() + 1 << endl;
            }

        }while((lineNum <= 0) || (lineNum > m_editor.GetLineCount() + 1));
    }
    return lineNum;
}


// Name - GetFileName
// Desc - Prompts user for file name. Stores in m_fileName
// Preconditions - None
// Postconditions - Returns file name entered
string TextEditor::GetFileName(){return m_fileName;}

// Name - Start
// Desc - Calls MainMenu. Takes menu response and uses switch statement to
//        call corresponding function (display just calls DisplayDocument)
//        Keeps calling until user enters 8 (quit).
// Preconditions - None
// Postconditions - Keeps asking user what to do until they enter 8 (quit).
void TextEditor::Start(){
    MainMenu();
}

// Name - InsertLine
// Desc - Inserts a new line into the document(m_editor). Asks user where to
//        insert the new line by calling GetLineNumber. Inserts the new line before
//        the line chosen.
// Preconditions - None
// Postconditions - Inserts line into document (m_editor).
void TextEditor::InsertLine(){
    // variable
    string lineInsert;
    
    //print and display functions
    cout << "**Insert Line**" << endl;
    m_editor.DisplayDocument();

    //Getline and input statements
    int lineNum = GetLineNumber(0);
    cout << "Enter Text: ";
    cin.ignore();
    getline(cin, lineInsert);

    //Adds new text element
    m_editor.InsertLine(lineInsert, lineNum);
    cout << "\nAdded a new line. \n" << endl;
}

// Name - DeleteLine
// Desc - Checks to make sure the document(m_editor) has lines. If it does,
//        calls GetLineNumber. Then deletes line from document.
// Preconditions - Document has at least one line.
// Postconditions - Removes line from document (m_editor).
void TextEditor::DeleteLine(){

    //checks if there are any lines to delete
    if(m_editor.GetLineCount() == 0){
        cout << "There are no lines to delete \n" << endl;
        return;
    }

    //print statement
    cout << "**Delete Line**" << endl;

    //displays lines
    m_editor.DisplayDocument();

    //runs getline number
    int lineNum = GetLineNumber(1);

    //runs DeleteLine in Document.cpp
    m_editor.DeleteLine(lineNum -1);
}

// Name - EditLine
// Desc - Checks to make sure the document(m_editor) has lines. If it does,
//        calls GetLineNumber. Updates the text in the chosen line.
// Preconditions - Document has at least one line.
// Postconditions - Updates line from document (m_editor).
void TextEditor::EditLine(){
    //variables
    string lineText;

    //runs if there are no lines
    if(m_editor.GetLineCount() == 0){
        cout << "There are no lines to edit \n" << endl;
        return;
    }

    //print statement
    cout << "**Edit Line**" << endl;

    //displays lines to edit
    m_editor.DisplayDocument();

    //runs getline number
    int lineNum = GetLineNumber(1);

    //gets text for editing
    cout << "Enter Text: ";
    cin.ignore();
    getline(cin, lineText);

    //runs EditLine in Document.cpp
    m_editor.EditLine(lineNum, lineText);
}

// Name - SearchDocument
// Desc - Checks to make sure the document(m_editor) has lines. If it does,
//        asks user which text to search for. Displays all lines that have
//        the matching text.
// Preconditions - Document has at least one line.
// Postconditions - Displays line from document (m_editor).
void TextEditor::SearchDocument(){
    
    //variables
    string word;

    //runs if there are no lines to search
    if(m_editor.GetLineCount() == 0){
        cout << "There are no lines to search \n" << endl;
        return;
    }

    //runs search document
    cout << "**Search Document**" << endl;
    cout << "Enter word to search: ";

    //gets word to search
    cin.ignore();
    getline(cin, word);

    //runs SearchWord in Document.cpp
    m_editor.SearchWord(word);
}

// Name - LoadFile
// Desc - Asks user for the file name. Opens file. Inserts lines from file
//        into existing document (m_editor). Appends document (m_editor).
// Preconditions - None
// Postconditions - Inserts text from file into document (m_editor).
void TextEditor::LoadFile(){
    //variables
    string myFile;

    //print statements
    cout << "**Load File**" << endl;
    cout << "Enter the file name: ";

    //gets file name
    cin.ignore();
    getline(cin, myFile);

    //runs LoadFromFile in Document.cpp
    m_editor.LoadFromFile(myFile);
    cout << "\n" << endl;

}

// Name - SaveFile
// Desc - Asks user for the file name. Opens file. Writes out all lines from
//        document (m_editor) to the file.
// Preconditions - None
// Postconditions - Inserts text from document (m_editor) into file.
void TextEditor::SaveFile(){
    //variables
    string myFile;

    //runs if there is nothing to save
    if(m_editor.GetLineCount() == 0){
        cout << "No Lines to save \n" << endl;
        return;
    }

    //print statements
    cout << "** Save File **" << endl;
    cout << "Enter the file name: ";

    //gets file name
    cin.ignore();
    getline(cin, myFile);

    //runs SaveToFile in Document.cpp
    m_editor.SaveToFile(myFile);

    //print statment
    cout << '\n' << endl;
    
}
