#pragma once

#include <iostream>
#include "clsPerson.h"
#include <vector>
#include "clsString.h"
#include "clsDate.h"
#include <fstream>
#include "clsUtil.h"


class clsUsers : public clsPerson

{
private:
	enum enMode{ enEmptyMode = 0, enUpdateMode = 1, enAddNewMode = 2 };

	enMode _Mode;
	string _UserName;
	string _Password;
	short _Permissions;

	bool _DeleteForMark = false;

	string _PrepareLoginRecord(string Sepertor = "#//#")

	{
		string stDataLine = "";
		
		stDataLine += clsDate::GetSystemDate() + Sepertor;
		stDataLine += UserName + Sepertor;
		stDataLine += clsUtil::EncryptText(Password) + Sepertor;
		stDataLine += to_string(Permissions);

		return stDataLine;
	}

	static clsUsers _ConvertDataLineUsersToObject(string DataLine, string Seperato = "#//#")
	{
		vector <string> V = clsString::Split(DataLine, Seperato);

		return clsUsers(enMode::enUpdateMode, V[0], V[1], V[2], V[3], V[4], clsUtil::DecryptText(V[5], 1), stoi(V[6]));
	}

	static string _ConvertObjectUsersToLine(clsUsers Users, string Seperator = "#//#")
	{
		string DataLine = "";

		DataLine += Users.FirstName + Seperator;
		DataLine += Users.LastName + Seperator;
		DataLine += Users.Email + Seperator;
		DataLine += Users.Phone + Seperator;
		DataLine += Users.UserName + Seperator;
		DataLine += clsUtil::EncryptText(Users.Password) + Seperator;
		DataLine += to_string(Users.Permissions);

		return DataLine;

	}

	static vector <clsUsers> _LoadUsersDataFromFile()
	{
		vector <clsUsers> vUsers;

	    fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string DataLint = "";
			while (getline(MyFile, DataLint))
			{
				clsUsers Users = _ConvertDataLineUsersToObject(DataLint);
				vUsers.push_back(Users);
			}

			MyFile.close();
		}
		return vUsers;
		
	}

	void _SaveUsersDataToFile(vector <clsUsers> vUsers)
	{
		fstream MyFile;

		MyFile.open("Users.txt", ios::out);

		if (MyFile.is_open())
		{
			string DataLine = "";

			for (clsUsers &Users : vUsers)
			{
				if (Users._DeleteForMark == false)
				{
					DataLine = _ConvertObjectUsersToLine(Users);
					MyFile << DataLine << endl;

				}
			}

			MyFile.close();
		}
	}

	void _AddDataLineToFile(string DataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << DataLine << endl;

			MyFile.close();
		}

	}

	void Update()
	{
		vector <clsUsers> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUsers &Users : _vUsers)
		{
			Users = *this;
			break;
		}

		_SaveUsersDataToFile(_vUsers);
	}
	
	void AddNew()
	{
		return _AddDataLineToFile(_ConvertObjectUsersToLine(*this));
	}

	static clsUsers _GetEmptyUsersObject()
	{
		return clsUsers(enMode::enEmptyMode, "", "", "", "", "", "", 0);
	}

public:

	enum enPermissions { enAll = -1, enClientsLst = 1, enAddNewClient = 2, 
		enDeleteCleint = 4, enUpdateClient = 8, enFindClient = 16,
		enTransactionmenue = 32, enManageUsers = 64, enLoginRegister = 128
	};

	clsUsers(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, short Permissions)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password =  Password;
		_Permissions = Permissions;
	}

	struct stLoginRegisterRecord
	{
		string DateTime;
		string UserName;
		string Password;
		short  Permissions;
	};

	void RejesterLogin()
	{
		fstream MyFile;
		string stDataLine = _PrepareLoginRecord();
		MyFile.open("Date.txt", ios::out | ios::app);
		
		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;
			MyFile.close();
		}
	}

	static stLoginRegisterRecord ConvertDateLineRejacterToRecord(string DateLine, string Seperator = "#//#")
	{
		stLoginRegisterRecord sDate;

		vector <string> vString = clsString::Split(DateLine, Seperator);

		sDate.DateTime = vString[0];
		sDate.UserName = vString[1];
		sDate.Password = clsUtil::DecryptText(vString[2], 1);
		sDate.Permissions = stoi(vString[3]);
		return sDate;

	}

	static vector <stLoginRegisterRecord> GetLoginRigisterRecord()
	{
		vector <stLoginRegisterRecord> vDate;
		fstream MyFile;
		MyFile.open("Date.txt", ios::in);

		if (MyFile.is_open())
		{
			stLoginRegisterRecord Date;
			string DataLine = "";
			while (getline(MyFile, DataLine))
			{
				Date = ConvertDateLineRejacterToRecord(DataLine);
				vDate.push_back(Date);
			}
			MyFile.close();

		}
		return vDate;
	}

	bool IsEmpty()
	{
		return (_Mode == enEmptyMode);
	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	string GetUserName()
	{
		return _UserName;
	}
	_declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassword(string Password)
	{
		_Password = Password;
	}

	string GetPassword()
	{
		return _Password;
	}
	_declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(short Permissions)
	{
		_Permissions = Permissions;
	}

	short GetPermissions()
	{
		return _Permissions;
	}
	_declspec(property(get = GetPermissions, put = SetPermissions)) short Permissions;

	void SetDeleteForMark(bool DeleteForMark)
	{
		_DeleteForMark = DeleteForMark;
	}

	bool GetDeleteForMark()
	{
		return _DeleteForMark;
	}
	_declspec(property(get = GetDeleteForMark, put = SetDeleteForMark)) bool DeleteForMark;

	static void _PrintClient(clsUsers Users)
	{
		cout << "\n\tCleint Card";
		cout << "\n__________________________";
		cout << "\nFirst Name  :" << Users.FirstName;
		cout << "\nLast Name   :" << Users.LastName;
		cout << "\nFull Name   :" << Users.FullName();
		cout << "\nEmail       :" << Users.Email;
		cout << "\nPhone       :" << Users.Phone;
		cout << "\nUser Name   :" << Users.UserName;
		cout << "\nPassword    :" << Users.Password;
		cout << "\nPermissions :" << to_string(Users.Permissions);
		cout << "\n__________________________";
	}

	static clsUsers Find(string UserName)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);

		if (Myfile.is_open())
		{
			string DataLine = "";
			while (getline(Myfile, DataLine))
			{
				clsUsers U = _ConvertDataLineUsersToObject(DataLine);

				if (U.UserName == UserName)
				{
					Myfile.close();

					return U;
				}
			}

			Myfile.close();
		}

		return clsUsers::_GetEmptyUsersObject();
	}

	static clsUsers Find(string UserName, string Password)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);

		if (Myfile.is_open())
		{
			string DataLine = "";
			while (getline(Myfile, DataLine))
			{
				clsUsers U = _ConvertDataLineUsersToObject(DataLine);

				if (U.UserName == UserName && U.Password == Password)
				{
					Myfile.close();

					return U;
				}
			}

			Myfile.close();
		}

		return clsUsers::_GetEmptyUsersObject();
	}

	bool ChechAccessPerMissions(enPermissions Permissions)
	{
		if (this->Permissions == enPermissions::enAll)
			return true;
		if ((Permissions & this->Permissions) == Permissions)
			return true;
		return false;
    }

	enum enSaveResults { svFailedEmptyObject = 0, svSuccessded = 1, svFailedUserNameExists = 2 };

	enSaveResults Save()
	{
		switch (_Mode)
		{
		case clsUsers::enEmptyMode: 
		{
			return svFailedEmptyObject;
			break;
		}
			
		case clsUsers::enUpdateMode:
		{
			Update();
			return svSuccessded;
			break;
		}
			
		case clsUsers::enAddNewMode:
		{
			if (IsUserExists(UserName))
			{
				return svFailedUserNameExists;
			}

			else
			{
				AddNew();
				_Mode = enMode::enUpdateMode;
				return svSuccessded;
			}
		}
		
		}
	}

	bool Delete()
	{
		vector <clsUsers> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUsers& Users : _vUsers)
		{
			if (Users.UserName == UserName)
			{
				Users._DeleteForMark = true;
				break;
			}

		}
		_SaveUsersDataToFile(_vUsers);
		*this = clsUsers::_GetEmptyUsersObject();

		return true;
	}

	static vector <clsUsers> GetUserList()
	{
		return _LoadUsersDataFromFile();
	}

	static clsUsers GetAddNewUsersObject(string UserName)
	{
		return clsUsers(enMode::enAddNewMode, "", "", "", "", UserName, "", 0);
	}

	static bool IsUserExists(string UserName)
	{
		clsUsers Users = clsUsers::Find(UserName);
		return (!Users.IsEmpty());
	}
};

