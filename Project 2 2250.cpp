//============================================================================
// Tiffany Redd
// CMP SCI 2250
// Project 2
//============================================================================

#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

// Creating a data type structure.
struct Word {
	string english;
	string piglatin;
};
// Prototypes
Word * splitSentence(const string words, int &size);
void convertToPigLatin(Word [], int);
void displayPigLatin(const Word [], int);

int main() {	// Main function.
	Word *split = nullptr;
	int numWords = 1;
	string sentence;

	cout << "Please enter a string to convert to PigLatin: \n";
	getline(cin, sentence);

	split = splitSentence(sentence,numWords); //Call to splitSentences

	convertToPigLatin(split,numWords);		// Call to convert to Pig Latin

	displayPigLatin(split,numWords);		//. Call to display Pig Latin results.

	delete[]split;							// Clear split array .
	split = nullptr;						// Set split array to null.

	return 0;
}

//Definitions
Word * splitSentence(const string words, int &size)
{
	string transition = words;
	int wordCount = 0;
	int wordSize = static_cast<int>(transition.size());
	Word *wordptr = nullptr;

	for (int i = 0; i < wordSize; i++)
	{
		transition[i] = tolower(static_cast<unsigned char>(transition[i]));// Change all characters in transition array to lower case.
	}

	for (int i = wordSize - 1; i >= 0; i--)
	{
		if (isspace(transition[i]) && i== 0)	// Delete spaces at the beginning of the string.
		{
			transition = transition.erase(i,1);
		}
		else if (isspace(transition[i]) && (isspace(transition[i-1]) || isspace(transition[i+1])))	// If two or more spaces between words, delete extra spaces.
		{
			transition = transition.erase(i,1);
		}
		else if (!isalpha(transition[i]) && !isspace(transition[i])) // Delete any character that is not a letter or a space.
		{
			transition = transition.erase(i,1);
		}
		else if (isalpha(transition[i]))	// Count number of words.
		{
			wordCount++;
			do
			{
				i--;
			}
			while (isalpha(transition[i]) && i > 0);
		}
	}

	size = wordCount;
	wordptr = new Word[size];

	for (int i = 0; i < size; i++)	// For loop to go through and populate the wordptr array.
	{
		wordptr[i].english = transition.substr(0,transition.find(' '));	// Using substring and find to search for whitespace to individually separate words into wordptr array.
		transition = transition.substr(transition.find(' ') + 1);
	}
	return wordptr;		// Return values of wordptr array to the main function.
}
void convertToPigLatin(Word wordArr[],int size)
{
	for (int i = 0; i < size; i++)
	{
		// If statement to identify lower case vowels from the passed array.
		if (wordArr[i].english[0] == 'a'|| wordArr[i].english[0] == 'e' || wordArr[i].english[0] == 'i' || wordArr[i].english[0] == 'o' || wordArr[i].english[0] == 'u')
		{
			wordArr[i].piglatin = wordArr[i].english;	// Populate Pig Latin member with English member's values.
			wordArr[i].piglatin += "way";				// Add suffix to words that begin with a vowel.
		}
		else	// Else statement to move the first letter of a word to the end and add the suffix for words beginning with a constant.
		{
			int wordArrSize = static_cast<int>(wordArr[i].english.length());
			for (int j = 1; j < wordArrSize; j++)
			{
				wordArr[i].piglatin += wordArr[i].english[j];
			}
			wordArr[i].piglatin += wordArr[i].english[0];
			wordArr[i].piglatin += "ay";
		}
	}
}
void displayPigLatin(const Word wordArr[], int size)
{
	cout << "Output:" << endl;
	for (int i = 0; i < size; i++)	// For loop to go through the C-String array and display the contents of the Pig Latin member of the array.
	{
		cout << wordArr[i].piglatin << " ";
	}
}
