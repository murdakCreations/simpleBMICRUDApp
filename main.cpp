#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdlib.h>

using namespace std;

class StudentData {
      public:
             char lastName[50]; 
             char firstName[50];
             char middleName[50];
             char interpretation[50];
             char searchStudentName[100];
             int age, id, numberOfLines, columnIndex, searchStudentNameOptionsResponse, updatePartIndex;
             string recordData, searchID;
             float weight, height, bmi;
             char viewRecordOptionsResponse, searchRecordIdentifier, searchStudentNameOptionsResponseValue[50];
             bool searchFound;
             char updatePartValue[50];
             int updateIndexes[2];
             
             void checkRecordIfEmpty()
             {
                  ifstream record("data.txt");
                  string recordInside;
                  record >> recordInside;
                  if(recordInside == "")
                  {
                   ofstream recordHeader("data.txt");
                   recordHeader << "ID,Last Name,First Name,Middle Name,Age,Weight,Height,BMI,Interpretation\n";
                   recordHeader.close();
                  }
                  record.close();
             }
             void autoGenerateID()
             {
                  numberOfLines = 0;
                  ifstream record("data.txt");
                  while(getline(record, recordData))
                  {
                   
                   numberOfLines++;
                  }
                  record.close();
                  ofstream tempFile("temp.txt", ios::app);
                  ifstream openDeletedNumber("deleted.txt");
                  int deletedNum;
                  while(openDeletedNumber >> deletedNum){}
                  id = numberOfLines + deletedNum;
                  cout << "Number of Lines: " << numberOfLines << endl;
                  cout << "New ID Number: " << id << endl;
             }
             
             void bmiInterpretation()
             {
                  cout << "Your BMI indicates that it is: ";
                  if(bmi < 18.5)
                  {
                         strcpy(interpretation, "underweight");
                         cout << interpretation;
                  }
                  if(bmi >= 18.5 && bmi <= 24.9)
                  {
                         strcpy(interpretation, "normal weight");
                         cout << interpretation;
                  }
                  if(bmi >= 25 && bmi <= 29.9)
                  {
                         strcpy(interpretation, "overweight");
                         cout << interpretation;
                  }
                  if(bmi >= 30 && bmi <= 34.9)
                  {
                         strcpy(interpretation, "class I obese");
                         cout << interpretation;
                  }
                  if(bmi >= 35 && bmi <= 39.9)
                  {
                         strcpy(interpretation, "class II obese");
                         cout << interpretation;
                  }
                  if(bmi >= 40)
                  {
                         strcpy(interpretation, "class III obese");
                         cout << "class III obese";
                  }
                  cout << "\n";
             }
             
             void bmiComputation()
             {
                  cout << "Student weight is: " << weight << "\n";
                  cout << "Student height is: " << height << "\n";
                  cout << "Student BMI is: ";
                  bmi = weight/(height*height);
                  cout << bmi;   
                  cout << "\n";
             }

             void recordHeight()
             {
                  
                  try
                  {
                   StudentData student;
                   cout << "Enter student height in meters: ";
                   cin >> height;
                  }
                  catch(int e)
                  {
                   cout << "An error occured.";
                  }
             }

             void recordWeight()
             {
                  try
                  {
                   StudentData student;
                   cout << "Enter student weight in kilograms: ";
                   cin >> weight;
                  }
                  catch(int e)
                  {
                   cout << "An error occured.";
                  }
             }

             void recordAge()
             {
                  try
                  {
                   cout << "Enter student age: ";
                   cin >> age;
                  }
                  catch(int e)
                  {
                   cout << "An error occured.";
                  }
             }

             void recordName()
             {
                  system("cls"); 
                  cin.ignore();
                  cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>\n\n";
                  cout << "Enter Student Last Name: ";
                  cin.getline(lastName, 50, '\n');
                  cout << "Enter Student First Name: ";
                  cin.getline(firstName, 50, '\n');
                  cout << "Enter Student Middle Name: ";
                  cin.getline(middleName, 50, '\n');
             }
             
             void getRecord()
             {
                  numberOfLines = 0;
                  ifstream record("data.txt");
                  while(getline(record, recordData))
                  {
                   numberOfLines++;
                   if ( numberOfLines == 0)
                   {
                        cout << recordData << endl;
                   }
                   else
                   {
                       columnIndex = 0;
                       stringstream recordLine(recordData);
                       string temp;
                       char delimeter = ',';
                       while(getline(recordLine, temp, delimeter))
                       {
                        cout << temp << "\t";
                        columnIndex++;
                       }
                       cout << endl;
                   }
                   
                  }
                  record.close();
             }
             
             void viewRecordOptions()
             {
                  cout << "Please select an option: (1) Update a Record, (2) Delete a Record (3) Back" << endl;
                  cin >> viewRecordOptionsResponse;
             }
             
             void searchRecord()
             {
                  cout << "Select an identifier to select a record: (1) ID, (2) Student Name" << endl;
                  cin >> searchRecordIdentifier;
                  string updateDelete = viewRecordOptionsResponse == '1' ? "update" : "delete";
                  switch(searchRecordIdentifier)
                  {
                   case '1':
                        cout << "Please enter the ID of the record you want to " << updateDelete << "." << endl;
                        cin >> searchID;
                        break;
                   case '2':
                        cout << "Search for: (1) Last Name, (2) First Name, (3) Middle Name" << endl;
                         cin >> searchStudentNameOptionsResponse;
                         switch(searchStudentNameOptionsResponse)
                         {
                          case 1:
                               strcpy(searchStudentNameOptionsResponseValue, "Last Name");
                               break;
                          case 2:
                               strcpy(searchStudentNameOptionsResponseValue, "First Name");
                               break;
                          case 3:
                               strcpy(searchStudentNameOptionsResponseValue, "Middle Name");
                               break;
                          default:
                                  break;
                         }
                        cin.ignore();
                        cout << "Please enter the Student Name of the record you want to " << updateDelete << " based on their " << searchStudentNameOptionsResponseValue << "." << endl;
                        cin.getline(searchStudentName, 100, '\n');
                        break;
                   default:
                           break;
                  }
                  
                  if(viewRecordOptionsResponse == '1')
                  {
                   cout << "Which part do you want to update? (1) Last Name, (2) First Name, (3) Middle Name, (4) Age, (5) Weight, or (6) Height" << endl;
                   cin >> updatePartIndex;
                   cout << "Enter the new value: ";
                   cin >> updatePartValue;
                  }
             }
             
             void searchBasedOnID()
             {
                  numberOfLines = 0;
                  ifstream record("data.txt");
                  while(getline(record, recordData))
                  {
                   // separate each row using comma as delimeter
                   stringstream recordWithComma(recordData);
                   string recordDisplay;
                   char displayDelimeter = ',';
                   int columnNumber = 0;
                   while(getline(recordWithComma, recordDisplay, displayDelimeter))
                   {
                    // check if searched id is equal to the ID or student name to be displayed
                    if((columnNumber == 0 && searchID == recordDisplay) || searchStudentName == recordDisplay)
                    {
                     updateIndexes[0] = numberOfLines;
                     updateIndexes[1] = updatePartIndex;
                    }
                    //increment column number
                    columnNumber++;
                   }
                   numberOfLines++;
                  }
                  record.close();
             }
             
             void updateRecord()
             {
                  numberOfLines = 0;
                  ifstream record("data.txt");
                  ofstream tempFile("temp.txt", ios::app);
                  while(getline(record, recordData))
                  {
                   // separate each row using comma as delimeter
                   stringstream recordWithComma(recordData);
                   string recordDisplay;
                   char displayDelimeter = ',';
                   int columnNumber = 0;
                   while(getline(recordWithComma, recordDisplay, displayDelimeter))
                   {
                    if(numberOfLines == updateIndexes[0] && columnNumber == updateIndexes[1] && columnNumber < 8)
                    {
                     tempFile << updatePartValue << ",";
                     cout << updatePartValue << "\t";
                     if(updateIndexes[1] == 5)
                     {
                      ofstream bmiFile("bmi.txt");
                      bmiFile << updatePartValue;
                      bmiFile.close();
                      ifstream bmiFileRead("bmi.txt");
                      while(bmiFileRead >> weight){}
                      bmiFileRead.close();
                      cout << "\n\nWeight: " << weight << "\n\n";
                     }
                     if(updateIndexes[1] == 6)
                     {
                      ofstream bmiFile("bmi.txt");
                      bmiFile << updatePartValue;
                      bmiFile.close();
                      ifstream bmiFileRead("bmi.txt");
                      while(bmiFileRead >> height){}
                      bmiFileRead.close();
                      cout << "\n\nHeight: " << height << "\n\n";
                     }
                    }
                    else if(numberOfLines == updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber == 5)
                    {
                     ofstream bmiFile("bmi.txt");
                     bmiFile << recordDisplay;
                     bmiFile.close();
                     ifstream bmiFileRead("bmi.txt");
                     while(bmiFileRead >> weight){}
                     bmiFileRead.close();
                     tempFile << recordDisplay << ",";
                     cout << "weight: " << recordDisplay << "\n";
                    }
                    else if(numberOfLines == updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber == 6)
                    {
                     ofstream bmiFile("bmi.txt");
                     bmiFile << recordDisplay;
                     bmiFile.close();
                     ifstream bmiFileRead("bmi.txt");
                     while(bmiFileRead >> height){}
                     bmiFileRead.close();
                     tempFile << recordDisplay << ",";
                     cout << "height: " << recordDisplay << "\n";
                    }
                    else if(numberOfLines == updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber == 7)
                    {
                     bmiComputation();
                     bmiInterpretation();
                     tempFile << bmi << ",";
                     cout << "bmi: " << bmi << "\t";
                    }
                    else if(numberOfLines == updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber == 8)
                    {
                     tempFile << interpretation << "\n";
                     cout << interpretation << "\n";
                    }
                    else if(numberOfLines == updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber < 8)
                    {
                     tempFile << recordDisplay << ",";
                     cout << recordDisplay << "\t";
                    }
                    else if(numberOfLines != updateIndexes[0] && columnNumber != 0 && columnNumber != updateIndexes[1] && columnNumber == 8)
                    {
                     tempFile << recordDisplay << "\n";
                     cout << endl;
                    }
                    else
                    {
                     tempFile << recordDisplay << ",";
                     cout << recordDisplay << "\t";
                    }
                    //increment column number
                    columnNumber++;
                   }
                   numberOfLines++;
                  }
                  record.close();
                  tempFile.close();
                  
                  int rowIndex = 0;
                  // transfer data from temp.txt to data.txt
                  ifstream readTempFile("temp.txt");
                  ofstream updateRecord("data.txt", ios::app);
                  while(getline(readTempFile, recordData))
                  {
                   if(rowIndex == 0)
                   {
                    ofstream updateAllRecord("data.txt");
                    updateAllRecord << recordData << "\n";
                    updateAllRecord.close();
                   }
                   else
                   {
                    updateRecord << recordData << "\n";
                   }
                   
                   rowIndex++;
                  }
                  readTempFile.close();
                  updateRecord.close();
                  
                  // delete temporary files
                  remove("temp.txt");
                  remove("bmi.txt");
             }

             void deleteRecord()
             {
                  numberOfLines = 0;
                  ifstream record("data.txt");
                  ofstream tempFile("temp.txt", ios::app);
                  ifstream openDeletedNumber("deleted.txt");
                  int deletedNum;
                  while(openDeletedNumber >> deletedNum){}
                  deletedNum = deletedNum + 1;
                  ofstream deletedNumber("deleted.txt");
                  deletedNumber << deletedNum;
                  openDeletedNumber.close();
                  deletedNumber.close();
                  while(getline(record, recordData))
                  {
                   if(numberOfLines != updateIndexes[0])
                   {
                    tempFile << recordData << "\n";
                   }
                   numberOfLines++;
                  }
                  record.close();
                  tempFile.close();
                  
                  int rowIndex = 0;
                  // transfer data from temp.txt to data.txt
                  ifstream readTempFile("temp.txt");
                  ofstream updateRecord("data.txt", ios::app);
                  while(getline(readTempFile, recordData))
                  {
                   if(rowIndex == 0)
                   {
                    ofstream updateAllRecord("data.txt");
                    updateAllRecord << recordData << "\n";
                    updateAllRecord.close();
                   }
                   else
                   {
                    updateRecord << recordData << "\n";
                   }
                   rowIndex++;
                  }
                  readTempFile.close();
                  updateRecord.close();
                  
                  // delete temp.txt file
                  remove("temp.txt");
             }             
             
};

int main()
{
    StudentData student;
    int response;
    
    while(response != 3)
    {
     system("cls");
     cout << "Hello, World!\n";
     cout << "Welcome to the BMI Management System! How may I help you today?\n";
     cout << "Please choose an option below. Enter the number of the desired option\n";
     cout << "(1) View Records\n";
     cout << "(2) Create New Record\n";
     cout << "(3) Exit\n";
     cout << "\nEnter your response here: ";
     cin >> response;
     
     if(response == 1)
     {
      while(student.viewRecordOptionsResponse != '3')
      {
       system("cls");
       student.checkRecordIfEmpty();
       student.getRecord();
       student.viewRecordOptions();
       if(student.viewRecordOptionsResponse != '3')
       {
        student.searchRecord();
        student.searchBasedOnID();
        if(student.viewRecordOptionsResponse == '1')
        {
         student.updateRecord();
        }
        if(student.viewRecordOptionsResponse == '2')
        {
         student.deleteRecord();
        }
       }
      }
      student.viewRecordOptionsResponse = ' ';
     }
     if(response == 2)
     {
      student.autoGenerateID();
      student.recordName();
      student.recordAge();
      student.recordWeight();
      student.recordHeight();
      student.bmiComputation();
      student.bmiInterpretation();
      // create new record   
      ofstream newRecord("data.txt", ios::app);
      newRecord << student.id;
      newRecord << ",";
      newRecord << student.lastName;
      newRecord << ",";
      newRecord << student.firstName;
      newRecord << ",";
      newRecord << student.middleName;
      newRecord << ",";
      newRecord << student.age;
      newRecord << ",";
      newRecord << student.weight;
      newRecord << ",";
      newRecord << student.height;
      newRecord << ",";
      newRecord << student.bmi;
      newRecord << ",";
      newRecord << student.interpretation;
      newRecord << "\n";
      newRecord.close();
     }
    }
    
    system("PAUSE");
    return EXIT_SUCCESS;
}
