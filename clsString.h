#pragma once
#include <iostream>
#include <vector>
using namespace std;


class clsString
{
private:
    string _value;

public:
    void SetValue(string text)
    {
        _value = text;
    }

    string GetValue()
    {
        return _value;
    }
    __declspec(property(get = GetValue, put = SetValue)) string Value;

    static void printfirstLetter(string Value)
    {
        bool IsFirstLetter = true;
        for (short i = 0; i < Value.length(); i++)
        {
            if (Value[i] != ' ' && IsFirstLetter)
            {
                cout << Value[i] << " ";
            }
            IsFirstLetter = (Value[i] == ' ') ? true : false;
        }
    }

    void printfirstLetter()
    {
        return printfirstLetter(_value);
    }

    static string upperFirstLetter(string Value)
    {


        bool IsFirsetLetter = true;
        for (short i = 0; i < Value.length(); i++)
        {
            if (Value[i] != ' ' && IsFirsetLetter)
            {
                Value[i] = toupper(Value[i]);
            }
            IsFirsetLetter = (Value[i] == ' ') ? true : false;
        }
        return Value;
    }

    static string UpperFirstLetter(string Value)
    {


        bool IsFirsetLetter = true;
        for (short i = 0; i < Value.length(); i++)
        {
            if (Value[i] != ' ' && IsFirsetLetter)
            {
                Value[i] = toupper(Value[i]);
                int j = i + 1;
                while (j < Value.length() && Value[j] != ' ')
                {
                    Value[j] = tolower(Value[j]);
                    j++;
                }
            }
            IsFirsetLetter = (Value[i] == ' ') ? true : false;
        }
        return Value;
    }

    string upperFirstLetter()
    {
        return upperFirstLetter(_value);
    }

    static string tolowerFirstLetter(string Value)
    {
        bool IsFirstLetter = true;
        for (short i = 0; i < Value.length(); i++)
        {
            if (Value[i] != ' ' && IsFirstLetter)
            {
                Value[i] = tolower(Value[i]);
            }
            IsFirstLetter = (Value[i] == ' ') ? true : false;

        }
        return Value;
    }

    string tolowerFirstLetter()
    {
        return tolowerFirstLetter(_value);
    }

    static string toupperForEachstring(string Value)
    {
        for (short i = 0; i < Value.length(); i++)
        {
            Value[i] = toupper(Value[i]);
        }
        return Value;
    }

    string toupperForEachstring()
    {
        return toupperForEachstring(_value);
    }

    static string tolowerForEachstring(string Value)
    {
        for (short i = 0; i < Value.length(); i++)
        {
            Value[i] = tolower(Value[i]);
        }
        return Value;
    }

    string tolowerForEachstring()
    {
        return tolowerForEachstring(_value);
    }

    static short countCabtalLetter(string Value)
    {
        short CabtilLetter = 0;
        for (short i = 0; i < Value.length(); i++)
        {
            if (isupper(Value[i]))
                CabtilLetter++;
        }
        return CabtilLetter;
    }

    short countCabtalLetter()
    {
        return countCabtalLetter(_value);
    }

    static short countSmallLetter(string Value)
    {
        short SmallLetter = 0;
        for (short i = 0; i < Value.length(); i++)
        {
            if (islower(Value[i]))
                SmallLetter++;
        }
        return SmallLetter;
    }

    short countSmallLetter()
    {
        return countSmallLetter(_value);
    }

    static  short CountLetter(string S1, char Letter, bool MachCase = true)
    {
        short Counter = 0;

        // «·„—Ê— ⁄·Ï ﬂ· Õ—› ›Ì «·‰’
        for (short i = 0; i < S1.length(); i++)
        {
            if (S1[i] == Letter)
                Counter++;
        }

        return Counter;
    }

    short CountLetter(char Letter, bool MachCase = true)
    {
        CountLetter(_value, Letter, MachCase);
    }

    static bool VowelChar(char c1)
    {
        c1 = tolower(c1);
        return ((c1 == 'a') || (c1 == 'e') || (c1 == 'i') || (c1 == 'o') || (c1 == 'u'));
    }

    static short countVowelInString(string Value)
    {
        short counter = 0;
        for (short i = 0; i < Value.length(); i++)
        {
            if (VowelChar(Value[i]))
            {
                counter++;
            }
        }
        return counter;
    }

    short countVowelInString()
    {
        return countVowelInString(_value);
    }

    static void printVowelInString(string s1)
    {
        for (short i = 0; i < s1.length(); i++)
        {
            if (VowelChar(s1[i]))
                cout << s1[i] << " ";
        }
    }

    void printVowelInString()
    {
        return printVowelInString(_value);
    }

    static void PrintEachWordInString(string Value)
    {
        string delim = " ";                 // «·›«’· »Ì‰ «·ﬂ·„« 
        cout << "\nYour string words are:\n\n";

        size_t pos = 0;
        string sWord;

        // «»ÕÀ ⁄‰ «·›«’· ›Ì «·‰’ Õ Ï  ‰ ÂÌ «·ﬂ·„« 
        while ((pos = Value.find(delim)) != string::npos) {
            sWord = Value.substr(0, pos);      // «Õ’· ⁄·Ï «·ﬂ·„… „‰ «·»œ«Ì… ≈·Ï „Êﬁ⁄ «·›«’·

            if (sWord != "") {
                cout << sWord << endl;      // «ÿ»⁄ «·ﬂ·„… ≈–« ·„  ﬂ‰ ›«—€…
            }

            // «„”Õ «·Ã“¡ «·–Ì ÿ»⁄ Â («·ﬂ·„… + «·›«’·) „‰ «·‰’
            Value.erase(0, pos + delim.length());
        }
        if (Value != "")
        {
            cout << Value;
        }

    };

    void PrintEachWordInString()
    {
        PrintEachWordInString(_value);
    }

    static short CountWords(string S1)
    {
        string delim = " "; // delimiter („”«›…)
        short Counter = 0;
        size_t pos = 0;
        string sWord;

        // «·»ÕÀ ⁄‰ «·„”«›« 
        while ((pos = S1.find(delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // «” Œ—«Ã «·ﬂ·„… ﬁ»· «·„”«›…

            if (sWord != "")
            {
                Counter++;
            }

            // Õ–› «·ﬂ·„… Ê«·„”«›… ··«‰ ﬁ«· ·„« »⁄œÂ«
            S1.erase(0, pos + delim.length());
        }

        // Õ”«» ¬Œ— ﬂ·„… »⁄œ «‰ Â«¡ «·Õ·ﬁ…
        if (S1 != "")
        {
            Counter++;
        }

        return Counter;
    }

    short CountWords()
    {
        CountWords(_value);
    }

    static vector<string> Split(string S1, string Delim )
    {
        vector<string> vString;
        size_t pos = 0;
        string sWord;

        // «” Œœ«„ find ··Õ’Ê· ⁄·Ï „Êﬁ⁄ «·‹ delimiter
        while ((pos = S1.find(Delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // «” Œ—«Ã «·ﬂ·„… ﬁ»· «·‹ delimiter

            if (sWord != "")
            {
                vString.push_back(sWord);
            }

            // Õ–› «·ﬂ·„… + «·‹ delimiter
            S1.erase(0, pos + Delim.length());
        }

        // ≈÷«›… ¬Œ— ﬂ·„… »⁄œ «‰ Â«¡ «·Õ·ﬁ…
        if (S1 != "")
        {
            vString.push_back(S1);
        }

        return vString;
    }

    vector<string> Split(string Delim)
    {
        return Split(_value, Delim);
    }

    string JoinString(vector<string> vString, string Seperator)
    {
        string S1 = "";

        for (string& s : vString)
        {
            S1 = S1 + s + Seperator;
        }

        // ≈“«·… «·‹ Delim «·√ŒÌ—
        return S1.substr(0, S1.length() - Seperator.length());
    }

    static string JoinString(string arrString[], short Length, string Delim)
    {

        string S1 = "";

        for (short i = 0; i < Length; i++)
        {
            S1 = S1 + arrString[i] + Delim;
        }

        return S1.substr(0, S1.length() - Delim.length());

    }

    string ReverseWordsInString(string S1)
    {
        vector<string> vString;
        string S2 = "";

        //  ﬁ”Ì„ «·‰’ ≈·Ï ﬂ·„« 
        vString = Split(S1, " ");

        // ≈‰‘«¡ iterator ›Ì ‰Â«Ì… «·‹ vector
        vector<string>::iterator iter = vString.end();

        // «·„—Ê— ⁄·Ï «·ﬂ·„«  »«·⁄ﬂ”
        while (iter != vString.begin())
        {
            --iter;
            S2 += *iter + " ";
        }

        // ≈“«·… «·›—«€ «·√ŒÌ—
        if (!S2.empty())
            S2 = S2.substr(0, S2.length() - 1);

        return S2;
    }

    string ReverseWordsInString()
    {
        return ReverseWordsInString(_value);
    }

    static string ReplaceWordInStringUsingBuiltInFunction(string Value, string StringToReplace, string sRepalceTo)
    {

        size_t pos = Value.find(StringToReplace);

        while (pos != std::string::npos)
        {
            Value = Value.replace(pos, StringToReplace.length(), sRepalceTo);

            // «·»ÕÀ ⁄‰ «·„Êﬁ⁄ «· «·Ì
            pos = Value.find(StringToReplace);
        }

        return Value;
    }

    string ReplaceWordInStringUsingBuiltInFunction(string StringToReplace, string sRepalceTo)
    {
        ReplaceWordInStringUsingBuiltInFunction(_value, StringToReplace, sRepalceTo);
    }

    static string RemovePunctuationsFromString(string Value)
    {
        string S2 = "";

        // «·„—Ê— ⁄·Ï ﬂ· Õ—› ›Ì «·‰’
        for (short i = 0; i < Value.length(); i++)
        {
            // ≈–« «·Õ—› ·Ì” —„“  —ﬁÌ„
            if (!ispunct(Value[i]))
            {
                S2 += Value[i]; // ≈÷«› Â ··‰’ «·ÃœÌœ
            }
        }

        return S2;
    }

    string RemovePunctuationsFromString()
    {
        return RemovePunctuationsFromString(_value);
    }

   
};


