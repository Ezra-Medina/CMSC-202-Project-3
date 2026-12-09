#include "Document.h"
using namespace std;

// Name - Document() - Default constructor
// Desc - Creates an empty Document (linked list)
// Preconditions - None
// Postconditions - Sets m_head to nullptr and m_lineCount = 0
Document::Document(){
    m_head = nullptr;
    m_lineCount = 0;
}

// Name - ~Document() - Destructor
// Desc - Removes all lines from Document (removes all nodes from linked list)
// Preconditions - None
// Postconditions - Removes all lines and sets m_head to nullptr
//                  and m_lineCount = 0
Document::~Document(){
    Line *temp = m_head;
    while(temp != nullptr){
        m_head = temp->GetNext();
        delete temp;
        temp = m_head;
    }
    m_head = nullptr;
    m_lineCount = 0;
}


// Name - InsertLine(string,int)
// Desc - Inserts a new line (node) into the Document (linked list)
//        Dynamically allocates new line and inserts line in position
//        indicated. Inserts the line **before** the position.
//        For example, if position 1 then inserts a new first line to the Document
// Preconditions - Document exists
// Postconditions - New line inserted into the Document
void Document::InsertLine(string text, int position){

    // validates line
    if (position > m_lineCount+1 || position < 0){
        cout << "Invalid input. Please Try again" << endl;
        return;
    }
    
    //creates new line node
    Line *newText = new Line(text);
    
    //positions node at the front of the linked list
    if(position == 1){
        newText->SetNext(m_head);
        m_head = newText;
    }


    //positions node at any point in the linked list
    else{
        Line *curr = m_head;
        for(int i = 1; i < position - 1; i++){
            curr = curr->GetNext();
        }
        newText->SetNext(curr->GetNext());
        curr->SetNext(newText);
    }

    //adds to the line count
    m_lineCount++;
  }

// Name - DeleteLine(int)
// Desc - Deletes a line from the Document at a provided position
//        Deletes the exact line chosen.
//        Indicates the document is empty if the Document has no lines
// Preconditions - Document exists and line exists
// Postconditions - Line removed from Document
void Document::DeleteLine(int position){

    //validates line
    if(position > m_lineCount || position < 0){
        cout << "Invalid Input. Please Try Again" << endl;
        return;
    }

    //subtracts from line count
    m_lineCount--;

    //print statment
    cout << "\nLine " << position + 1 << " has been deleted \n" << endl;

    //deletes first node of the list
    if(position == 0){
        Line *temp = m_head;
        m_head = temp->GetNext();
        delete temp;
    }

    //deletes any node of the list depending on input
    else{
        Line *curr = m_head->GetNext();
        Line *prev = m_head;
        int counter = 1;
        while(curr != nullptr){
            if(counter == position){
                prev->SetNext(curr->GetNext());
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->GetNext();
            counter++;
        }
}
}

// Name - EditLine(int, string)
// Desc - Edits the text in a specific Line at a provided position (line number).
//        Updates the string in a specific Line. Uses the exact line number.
//        Indicates the document is empty if the Document has no Lines
// Preconditions - Document exists and line exists.
// Postconditions - Line text updated at a provided position
void Document::EditLine(int position, string newText){
    
    //iterates through list
    Line *curr = m_head;
    for(int i = 1; i < position; i++){
        curr = curr->GetNext();
    }

    //sets text of the line equal to the text input
    curr->SetText(newText);
    
    //print statment
    cout << "\nEdited Line " << position << '\n' << endl;
}

// Name - DisplayDocument
// Desc - Iterates through the Document and displays all data in Line
//        Indicates the document is empty if the Document has no lines
// Preconditions - Document exists
// Postconditions - Displays all lines in Document
void Document::DisplayDocument(){

    //prints if there is no head pointer
    if(m_head == nullptr){
        cout << "Nothing To Display \n" << endl;
        return;
    }

    //variables
    Line *temp = m_head;
    int intNum = 1;

    //for loop for displaying text
    while(temp != nullptr){
        cout << intNum << ": " << temp->GetText() << endl;
        temp= temp->GetNext();
        intNum += 1;
    }
    cout << "\n";

}

// Name - SearchWord(string)
// Desc - Iterates through the Document and searches for provided text
//        Uses the "find" command in string
//        Returns any complete word or any substring.
//        For example, if you search for 'a' then it will
//           return any line that has an 'a' in any word.
//        Details: https://cplusplus.com/reference/string/string/find/
//        Indicates if string not found
// Preconditions - Document exists
// Postconditions - Indicates line number where found or not
void Document::SearchWord(string word){

    //variables
    size_t found;
    Line *curr = m_head;
    int counter = 0;
    found = curr->GetText().find(word);
        
    //checks to see if it is in the first line
    if(found != string::npos){

        //prints if word is in a line
        cout << "Word found in Line 1: " << curr->GetText() << endl;
        counter++;
    }
    
    //iterates through linked list
    for(int i = 1; i < m_lineCount; i++){
        curr = curr->GetNext();
        found = curr->GetText().find(word);
        
        //prints if a word is in a line
        if(found != string::npos){
            cout << "Word found in Line " << i + 1 << ": " << curr->GetText() << endl;
        }
        //adds to counter
        counter++;
        }
    
    //prints if the words aren't in the linked list
    if(counter == 0){
        cout << "Word not found in document" << endl;
    }
    cout <<'\n' << endl;
    }

// Name - SaveToFile(string)
// Desc - Iterates through the Document and saves all lines to
//        provided filename
// Preconditions - Document exists
// Postconditions - Writes all lines in Document to file
void Document::SaveToFile(string username){

    //opens file
    ofstream myFile(username);
    
    //checks to see if file is open
    if(myFile.is_open()){
        cout << "Saving File..."<< endl;
        Line *curr = m_head;

        //iterates and assigns a line to the file
        for(int i = 0; i < m_lineCount; i++){
                myFile << curr->GetText() << endl;
                curr = curr->GetNext();
        }
        
        //closes file
        myFile.close();
    }

    //runs if file isn't open
    else{
        cout << "File Cannot Be Opened" << endl;
    }
    
    

}
// Name - LoadFromFile(string)
// Desc - For each line in the input file, inserts one line
//        into the Document
// Preconditions - Document exists
// Postconditions - Writes all from file to Document
void Document::LoadFromFile(string filename){
    
    //variables
    ifstream myFile;
    string myText;
    myFile.open(filename);
    int counter = m_lineCount + 1;

    //inserts lines into the document
    if(myFile.is_open()){
    while(getline(myFile, myText, '\n')){
        InsertLine(myText, counter);
        counter++;
    }
    //closes file
    myFile.close();
    cout << "\nFile Loaded Successfully" << endl;
}
    //prints if file cannot be opened
    else{
        cout << "Cannot Open File" << endl;
    }
}
// Name - GetLineCount();
// Desc - Returns m_lineCount
// Preconditions - Document exists
// Postconditions - Returns m_lineCount
int Document::GetLineCount(){return m_lineCount;}