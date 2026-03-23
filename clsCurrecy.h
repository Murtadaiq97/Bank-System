#pragma once
#include<iostream>
#include <string>
#include "clsPerson.h"
#include "clsGlobal.h"
#include "clsString.h"
#include <vector>
#include <fstream>


class clsCurrecy
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1};
    enMode _Mode;

    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float  _Rate;




    static clsCurrecy _ConvertLineCurrencyToObject(string Line, string Seperator = "#//#")
    {
        vector <string> vString;
        vString = clsString::Split(Line, Seperator);

        return clsCurrecy(enMode::UpdateMode, vString[0], vString[1], vString[2], stof(vString[3]));

    }

    static string _ConvertClientsObjectToLine(clsCurrecy Clients, string Seperator = "#//#")
    {
        string stClientRecord;
        stClientRecord += Clients.Country() + Seperator;
        stClientRecord += Clients.CurrencyCode() + Seperator;
        stClientRecord += Clients.CurrencyName() + Seperator;
        stClientRecord += to_string(Clients.Rate());
        return stClientRecord;

    }

    static vector <clsCurrecy> _LoadCurrencyDateFromFile()
    {
        vector <clsCurrecy > vClients;

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsCurrecy Clients = _ConvertLineCurrencyToObject(DataLine);
                vClients.push_back(Clients);
            }

            MyFile.close();
        }
        return vClients;
    }

    static void _SaveClientsFromObjectToFile(vector <clsCurrecy> vClient)

    {
        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out);

        if (MyFile.is_open())
        {
            for (clsCurrecy& C : vClient)
            {
                string DateLine;

                DateLine = _ConvertClientsObjectToLine(C);

                MyFile << DateLine << endl;

            }
            MyFile.close();
        }
    }

    void _UpDate()
    {
        vector <clsCurrecy> _vClients;
        _vClients = _LoadCurrencyDateFromFile();

        for (clsCurrecy& C : _vClients)
        {
            if (C.CurrencyCode() == CurrencyCode())
            {
                C = *this;
                break;
            }
        }

        _SaveClientsFromObjectToFile(_vClients);

    }

    static clsCurrecy _GetEmptyClientObject()
    {
        return clsCurrecy(enMode::EmptyMode, "", "", "", 0);
    }

public:
    clsCurrecy(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
       
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    //Property Get
    string Country()
    {
        return _Country;
    }
    
    string CurrencyCode()
    {
        return _CurrencyCode;
    } 
    
    string CurrencyName()
    {
        return _CurrencyName;
    } 

    void UpdateRate(float NewRate)
    {
        _Rate = NewRate;
        _UpDate();
    }

    float Rate()
    {
        return _Rate;
    } 

    static clsCurrecy FindByCountry(string CurrencyCountry)
    {
        CurrencyCountry = clsString::toupperForEachstring(CurrencyCountry);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsCurrecy Client = _ConvertLineCurrencyToObject(DataLine);

                if (clsString::toupperForEachstring(Client.Country()) == CurrencyCountry)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();


        }

        return clsCurrecy::_GetEmptyClientObject();
    }

    static clsCurrecy FindByCode(string CurrencyCode)
    {
        CurrencyCode = clsString::toupperForEachstring(CurrencyCode);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsCurrecy Currency = _ConvertLineCurrencyToObject(DataLine);

                if (Currency.CurrencyCode() == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }

            MyFile.close();


        }

        return clsCurrecy::_GetEmptyClientObject();
    }
    //                                                       ÿ—Ìﬁ Ì
    //float CurrnencyCalculator(clsCurrecy Currency, float Amount)

    //{
    //    float D;
    //   

    //    if (CurrencyCode() == "USD")
    //        D = Amount * Currency.Rate();
    //    
    //    else if (Currency.CurrencyCode() == "USD")
    //        D = (Amount / Rate());

    //    else
    //    {
    //        D = (Amount / Rate());
    //        D = D * Currency.Rate();
    //    }
    //    
    //    return D;
    //}

    float ConvertToUSD(float Amount)
    {
        return (float)(Amount / Rate());
    }

    float ConvertToOtherCountry(float Amount, clsCurrecy Caurrency2)
    {
        float convertToUSA = ConvertToUSD(Amount);

        if (Caurrency2.CurrencyCode() == "USA")
        {
            return convertToUSA;
        }
        convertToUSA *= Caurrency2.Rate();

        return convertToUSA;

    }

    static bool IsCurrencyExists(string CurrencyCode)
    {
        clsCurrecy Currency = clsCurrecy::FindByCode(CurrencyCode);
        return (!Currency.IsEmpty());
    }

    static vector <clsCurrecy> GetCurrenciesList()
    {
        return _LoadCurrencyDateFromFile();
    }



};


