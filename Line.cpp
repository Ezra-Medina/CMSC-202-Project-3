#include "Line.h"
using namespace std;

Line::Line(){
    m_text = ' ';
    m_next = nullptr;
}

Line::Line(string text){
    m_text = text;
    m_next = nullptr;
}

string Line::GetText(){return m_text;}

Line* Line::GetNext(){return m_next;}


void Line::SetText(string text){m_text = text;}


void Line::SetNext(Line *next){m_next = next;}