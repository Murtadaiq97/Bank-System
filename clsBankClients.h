#pragma once

#include <string>
#include "clsPerson.h"
#include "clsGlobal.h"
#include "clsString.h"
#include <vector>
#include <fstream>

using namespace std;
class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2, };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float  _AccountBalance;

    bool   _MakedForDeleted = false;

    string _PrepareTransferLoginRecode(double Amount, clsBankClient DestinationClient,
        string UserName, string Seperator = "#//#")
    {
        string DataLine = "";

        DataLine += clsDate::GetSystemDate() + Seperator;
        DataLine += AccountNumber() + Seperator;
        DataLine += DestinationClient.AccountNumber() + Seperator;
        DataLine += to_string(Amount) + Seperator;
        DataLine += to_string(AccountBalance) + Seperator;
        DataLine += to_string(DestinationClient.AccountBalance) + Seperator;
        DataLine += UserName ;

        return DataLine;
       
    }

    static clsBankClient _ConvertClientsLintToObject(string Line, string Seperator = "#//#")
    {
        vector <string> vString;
        vString = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vString[0], vString[1], vString[2], vString[3], vString[4], vString[5], stof(vString[6]));

    }

    static string _ConvertClientsObjectToLine(clsBankClient Clients, string Seperator = "#//#")
    {
        string stClientRecord;
        stClientRecord += Clients.FirstName + Seperator;
        stClientRecord += Clients.LastName + Seperator;
        stClientRecord += Clients.Email + Seperator; 
        stClientRecord += Clients.Phone + Seperator;
        stClientRecord += Clients.AccountNumber() + Seperator;
        stClientRecord += Clients.PinCode + Seperator;
        stClientRecord += to_string(Clients.AccountBalance);

        return stClientRecord;

    }

    static vector <clsBankClient> _LoadClientsDateFromFile()
    {
        vector <clsBankClient > vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsBankClient Clients = _ConvertClientsLintToObject(DataLine);
                vClients.push_back(Clients);
            }

            MyFile.close();
        }
        return vClients;
    }

    static void _SaveClientsFromObjectToFile(vector <clsBankClient> vClient)

    {
        fstream MyFile; 
        MyFile.open("Clients.txt", ios::out);

        if (MyFile.is_open())
        {
            for (clsBankClient& C : vClient)
            {
                if (C._MakedForDeleted == false)
                {
                    string DateLine;

                    DateLine = _ConvertClientsObjectToLine(C);

                    MyFile << DateLine << endl;

                }
                
            }
            MyFile.close();
        }
    }

    void _UpDate()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDateFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }

        _SaveClientsFromObjectToFile(_vClients);

    }

    void _AddNew()
    {
        return (_AddDateLineToFile(_ConvertClientsObjectToLine(*this)));
    }
    
    void _AddDateLineToFile(string DataLine)
    {
        fstream MyFlie;
        MyFlie.open("Clients.txt", ios::out | ios::app);

        if (MyFlie.is_open())
        {
            MyFlie << DataLine << endl;

            MyFlie.close();
        }



    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

public:
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBanlace)
        :clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBanlace;
    }

    struct stTransferLogRecprod
    {
        string DateTime = "";
        string SourseAccountNumber = "";
        string DestinationAccountNumber = "";
        double Amount = 0;
        double SourseBalance = 0;
        double DestinationBalance = 0;
        string UserName = "";


    };

    static stTransferLogRecprod ConvertLintTransferLogToRecord(string DataLine, string Seperator = "#//#")
    {
        stTransferLogRecprod Transfer;
        vector <string> vString = clsString::Split(DataLine, Seperator);

        Transfer.DateTime = vString[0];
        Transfer.SourseAccountNumber = vString[1];
        Transfer.DestinationAccountNumber = vString[2];
        Transfer.Amount = stod(vString[3]);
        Transfer.SourseBalance = stod(vString[4]);
        Transfer.DestinationBalance = stod( vString[5]);
        Transfer.UserName = vString[6];
        
        return Transfer;

    }

    static vector <stTransferLogRecprod> LoadTransferFromFile()
    {
        vector <stTransferLogRecprod> vTransferLog;
        fstream MyFile;
        MyFile.open("Transfer.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine = "";
            stTransferLogRecprod TransferLog;
            while (getline(MyFile, DataLine))
            {
                TransferLog = ConvertLintTransferLogToRecord(DataLine);
                vTransferLog.push_back(TransferLog);
            }
            MyFile.close();
        }
        return vTransferLog;
    }

    void RegisterTransferLoginRecord(double Amount, clsBankClient DestinationClient,
        string UserName, string Seperator = "#//#")
    {
        string DataLine = _PrepareTransferLoginRecode(Amount, DestinationClient,
            UserName, Seperator = "#//#");

        fstream MyFile;
        MyFile.open("Transfer.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MakedForDeleted()
    {
        return _MakedForDeleted;
    }

    //Property Get
    string AccountNumber()
    {
        return _AccountNumber;
    }
    
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    //Property Get
    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    //Property Get
    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    void Print()
    {
        cout << "\nClient Card ";
        cout << "\n______________________________ ";
        cout << "\nFirst Name : " << FirstName;
        cout << "\nLast Name  : " << LastName;
        cout << "\nFull Name  : " << FullName();
        cout << "\nEmail      : " << Email;
        cout << "\nPhone      : " << Phone;
        cout << "\nAccount    : " << AccountNumber();
        cout << "\nBalance    : " << AccountBalance;
        cout << "\nPassword   : " << PinCode;
        cout << "\n______________________________ ";


    }

    static clsBankClient FindClient(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsBankClient Client = _ConvertClientsLintToObject(DataLine);

                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();


        }

        return clsBankClient::_GetEmptyClientObject();
    }

    static clsBankClient FindClient(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string DataLine;
            while (getline(MyFile, DataLine))
            {
                clsBankClient Client = _ConvertClientsLintToObject(DataLine);

                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();


        }

        return clsBankClient::_GetEmptyClientObject();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case clsBankClient::EmptyMode:
        {
            if (IsEmpty())
                return enSaveResults::svFaildEmptyObject;
            break;
        }

        case clsBankClient::UpdateMode:
        {
            _UpDate();
            return enSaveResults::svSucceeded;
            break;
        }

        case clsBankClient::AddNewMode:
        {
            if (IsClientExists(_AccountNumber))
            {
                return enSaveResults::svFaildAccountNumberExists;
            }

            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }

        }
    }

    static bool IsClientExists(string AccountNumber)
    {
        clsBankClient Client = FindClient(AccountNumber);
        return (!Client.IsEmpty());
    }

    bool Delete()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDateFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C._MakedForDeleted = true;

                break;
            }
        }

        _SaveClientsFromObjectToFile(_vClients);
        *this = _GetEmptyClientObject();

        return true;
    }

    static vector <clsBankClient> GetClientsList()
    {
        return _LoadClientsDateFromFile();
    }

    static double GetTotalBalances()
    {
        vector <clsBankClient> vClient = clsBankClient::GetClientsList();

        double TotalBalance = 0;

        for (clsBankClient C : vClient)
        {
            TotalBalance += C.AccountBalance;
        }
        return TotalBalance;

    }

    void Deposit(float Amount)
    {
        _AccountBalance += Amount;
        Save();
    }
    
    bool Withdraw(float Amount)
    {
         if(Amount <= 0)
             return false;

         if (GetAccountBalance() < Amount)
             return false;
         
         _AccountBalance -= Amount;
         Save();
         return true;

       
    }

    static vector <stTransferLogRecprod> GetTransfersLogList()
    {
        return LoadTransferFromFile();
    }

    bool TransferBalance(double Amount, clsBankClient &DestinationClient)
    {

        if (Amount > AccountBalance )
            return false;

        else
        {
            Withdraw(Amount);
            DestinationClient.Deposit(Amount);

            RegisterTransferLoginRecord(Amount, DestinationClient, Current.UserName);
            return true;

        }
        
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

};


