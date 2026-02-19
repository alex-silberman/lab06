// Include statements go here...
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cstdlib>

using namespace std;

// FUNCTION DECLARATIONS: YOU MUST DEFINE AND USE THESE (do not remove):
//      You can declare/define other functions if you like as well,
//      but you must use the 3 functions below.
// See lab description for more on these functions.

string findLastWord(string line);
void cleanUp(string &word);
bool compareWords(string word1, string word2);

int main() {
    // MISSING CODE HERE (you can remove these comments)
    // Create input stream object, then get a filename from user (check it too)
    // Read the lines in your file and check on rhyming, per our definition
    // Finally, print the results (see lab descriptions for examples)

    ifstream ifs;
    string fname;

    cout << "Enter filename: ";
    cin >> fname;

    ifs.open(fname);
    if (!ifs.is_open()) {
        cerr << "Cannot open " << fname << endl;
        exit(1);
    }

    string line;
    string prevWord = "";
    bool havePrev = false;
    int lineCount = 0;
    int rhymePairs = 0;

    while (getline(ifs, line)) {
        lineCount++;

        bool blank = true;
        for (char c : line) {
            if (!isspace(static_cast<unsigned char>(c))) {
                blank = false;
                break;
            }
        }
        if (blank) {
            havePrev = false;
            continue;
        }

        string currWord = findLastWord(line);

        if (havePrev && compareWords(prevWord, currWord)) {
            cout << prevWord << " and " << currWord << endl;
            rhymePairs++;
        }

        prevWord = currWord;
        havePrev = true;
    }

    if (rhymePairs == 0) {
        cout << "No rhymes found." << endl;
        cout << "There are " << lineCount << " lines in this poem." << endl;
    } else {
        if (rhymePairs == 1)
            cout << "There is 1 pair of rhyming words." << endl;
        else
            cout << "There are " << rhymePairs << " pairs of rhyming words." << endl;

        cout << fixed << setprecision(2);
        double density = (lineCount == 0) ? 0.0 : (double)rhymePairs / lineCount;

        cout << "There are " << lineCount
             << " lines in this poem, so the rhyme-line density is: "
             << density << endl;
    }

    ifs.close();
    return 0;
}


// Pre-Condition: The input string may contain punctuation and mixed case. Non-blank lines contain at least two words.
// Post-Condition: Returns the last word of the line after removing punctuation
string findLastWord(string line) {

    // Start from the end of the line and move backwards
    int i = line.size() - 1;
    while (i >= 0 && isspace(line[i]))
        i--;

    // Mark the end of the last word
    int end = i;

    while (i >= 0 && !isspace(line[i]))
        i--;

    // Extract the last word using substr
    string word = line.substr(i + 1, end - i);

    //remove punctuation + lowercase
    cleanUp(word);

    return word;
}

// Pre-Condition: Word may contain punctuation or uppercase letters.
// Post-Condition: Word is modified so it contains only lowercase letters.
void cleanUp(string &word) {

    string cleaned = "";

    // Loop through each character in the word
    for (char c : word) {

        // Keep only alphabetical characters
        if (isalpha(c))
            cleaned += tolower(c);
    }

    // Replace original word with new
    word = cleaned;
}


// Pre-Condition: Words are already cleaned and lowercase.
// Post-Condition: Returns true if the last two letters match
bool compareWords(string word1, string word2) {

    // If either word is too short, they cannot rhyme
    if (word1.size() < 2 || word2.size() < 2)
        return false;

    // Compares the last two characters of each word
    return word1.substr(word1.size() - 2) ==
           word2.substr(word2.size() - 2);
}