#include<iostream>
#include<fstream>
#include<string>
#include <limits>
#include <cstdlib>
#include <filesystem>
#include"result_summary.h"

namespace fs = std::filesystem;

using namespace std;
Result_Summary r;

int check(int i, string IN, string TR)
{
	int j = 0;
	int check = 0;
	while (i < IN.length() and j < TR.length())
	{
		if (IN[i] != TR[j])
		{
			if (static_cast<int>(TR[j]) >= 65 and static_cast<int>(TR[j]) <= 90 or static_cast<int>(TR[j]) >= 97 and static_cast<int>(TR[j]) <= 122)
			{
				if (static_cast<int>(IN[i]) >= 65 and static_cast<int>(IN[i]) <= 90 or static_cast<int>(IN[i]) >= 97 and static_cast<int>(IN[i]) <= 122)
				{
					if (static_cast<int>(TR[j]) - static_cast<int>(IN[i]) == 32 or static_cast<int>(TR[j]) + 32 == static_cast<int>(IN[i]))
					{
						i++;
						j++;
						if (j == TR.length())
						{
							check = 1;
							return 0;
						}
					}
					else
					{
						return 1;
					}
				}
				else
				{
					break;
				}
			}
			else
			{
				break;
			}

		}
		else
		{
			i++;
			j++;
			if (j == TR.length())
			{
				return 0;
			}
		}
	}
	if (check == 0)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

int search(string TARGET_S, string FILE_PATH)
{
	int i = 0;
	int co = 1;
	string INPUT_S;

	cout << "\nSearching file: " << FILE_PATH << '\n';

	ifstream SEARCH_FILE(FILE_PATH);

	if (!SEARCH_FILE)
	{
		cout << "FILE NOT OPENING\n";
		return 0;
	}
	int c = 1;
	int c1 = 1;
	cout << endl;
	int LINE = 1;
	while (getline(SEARCH_FILE, INPUT_S))
	{
		for (i = 0; i < INPUT_S.length();)
		{
			if (i + TARGET_S.length() <= INPUT_S.length())
			{
				if (INPUT_S[i] != ' ' and (INPUT_S[i + TARGET_S.length()] == ' ' or INPUT_S[i + TARGET_S.length()] == '?' or INPUT_S[i + TARGET_S.length()] == ',' or INPUT_S[i + TARGET_S.length()] == '.' or INPUT_S[i + TARGET_S.length()] == '!' or i + TARGET_S.length() == INPUT_S.length()))
				{
					if (i == 0)
					{
						c = check(i, INPUT_S, TARGET_S);
						if (c == 0)
						{
							cout << endl << co << ")     '" << TARGET_S << "' found in LINE " << LINE << endl;
							cout << "' " << INPUT_S << " '" << endl << endl;;
							c1 = 0;
							co++;
						}
					}
					else
					{
						if (INPUT_S[i - 1] == ' ' or INPUT_S[i - 1] == '.' or INPUT_S[i - 1] == ',' or INPUT_S[i - 1] == '!' or INPUT_S[i - 1] == '?')
						{
							c = check(i, INPUT_S, TARGET_S);
							if (c == 0)
							{
								cout << endl << co << ")     '" << TARGET_S << "' found in LINE " << LINE << endl;
								cout << "' " << INPUT_S << " '" << endl << endl;
								c1 = 0;
								co++;
							}
						}
					}
				}
			}
			i++;
		}
		LINE++;
	}
	if (c1 == 1)
	{
		cout << "target not found" << endl;
		for (i = 0; i < 50; i++)
		{
			cout << "-";
		}
		cout << endl;
		return 0;
	}
	for (i = 0; i < 50; i++)
	{
		cout << "-";
	}
	cout << endl;
	Result_Summary* r1 = &r;
	Result_Summary* r2 = new Result_Summary;
	while (r1->p != NULL)
	{
		r1 = r1->p;
	}
	r2->filename = FILE_PATH;
	r2->frequency = co-1;
	r2->p = NULL;
	r1->p = r2;
	return 0;
}

int summary()
{
	Result_Summary* r1;
	int c = 0;
	int i;
	cout << endl << "summary: " << endl;
	if (r.p == NULL)
	{
		cout << "\nNO SUMMARY TO PRINT\n";
		for (i = 0; i < 50; i++)
		{
			cout << "-";
		}
		cout << endl;
		return 0;
	}
	else
	{
		r1 = r.p;
	}
	while (r1->p != NULL)
	{
		cout << r1->filename << "       " << r1->frequency << endl;
		r1 = r1->p;
		c = 1;
	}
	if (r1->p == NULL)
	{
		cout << r1->filename << "       " << r1->frequency << endl;
		c = 1;
	}
	for (i = 0; i < 50; i++)
	{
		cout << "-";
	}
	cout << endl;
	return 0;
}
int main()
{
	cout << "welcome to MINISEARCH!!\n";
	int i;
	string FOLDER_PATH;
	string TARGET_S;
	r.filename = "FILENAME OR ADRESS";
	r.frequency = 0;
	r.p = NULL;
	cout << "Enter the folder's full path: ";
	if (!getline(cin, FOLDER_PATH))
	{
		return 1;
	}
	try
	{
		if (!fs::is_directory(FOLDER_PATH))
		{
			cout << "That path is not a folder.\n";
			return 1;
		}

		while (true)
		{
			cout << endl;
			cout << "\nEnter target, or :quit to exit: ";

			if (!getline(cin, TARGET_S) || TARGET_S == ":quit")
			{
				break;
			}
			cout << endl;
			for (i = 0; i < 50; i++)
			{
				cout << "-";
			}
			cout << endl;
			if (TARGET_S.empty())
			{
				cout << "Please enter a non-empty target.\n";
				continue;
			}

			int FILE_COUNT = 0;

			cout << endl;
			for (const auto& entry :
				fs::directory_iterator(FOLDER_PATH))
			{
				if (entry.is_regular_file() &&
					entry.path().extension() == ".txt")
				{
					FILE_COUNT++;
					search(TARGET_S, entry.path().string());
				}
			}

			if (FILE_COUNT == 0)
			{
				cout << "No .txt files found in this folder.\n";
			}
			else
			{
				cout << "\nFiles attempted: " << FILE_COUNT << '\n';
			}
			summary();
			r.p = NULL;
		}
	}
	catch (const fs::filesystem_error& error)
	{
		cout << "Folder access error: " << error.what() << '\n';
		return 1;
	}

	return 0;
}

