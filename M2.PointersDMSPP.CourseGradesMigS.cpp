//MigSee	CSC222 Prof.Schaffner

/*This program uses the Student struct to hold student data 
from a file and processes information held in the struct's 
members and displays the processed information with 
dynamically allocated memory to allow the file to be read 
to contain a variable amount of data.*/

#include <iostream>			//For input output user-program interaction and comprehension
#include <string>			//Name data uses string datatype
#include <fstream>			//For file access (student names and associated grades
#include <iomanip>			//For output formatting
using namespace std;

const bool debugging = false;	//bool value for debugging module dfunctions

//structure for the student datatype
struct Student {
	string name = "testname";
	int studentID = 9999;
	int* testScores = nullptr;
	double grade = -1;
	char gradeLetter = 'z';
};

//function prototypes
void fileRead(Student*&, int*, int*);				//Reads data from the file into the struct's members
void testGrade(Student*&, int*, int*);				//Averages the grades of each student
double classData(Student*&, int*, int*);			//Averages the class's grade as a whole: returns class grade
char romanization(Student*&, int*, int*, double*);	//Turns all averaged grades into letter grades: returns the class' letter grade
void printData(Student*&, int*, int*, double*, char*);	//Prints all data stored in the strucs and the returned whole class values

int main() {
	int studentCnt = 0;		//to store the amount of students
	int testsCnt = 0;		//to store the amount of tests
	double classAvg = 0;	//to store the returned value of the class' average score
	char classLetter = 'z';	//to store the returned letter grade of the class' average score
	Student* student = nullptr;		//for dynamically allocating an array of student objects
	int size = 0;			//the currently undefined variable for the size of the array

	fileRead(student, &studentCnt, &testsCnt);				//Takes references of the struct and important array index values and reads to file to assign values to them
	testGrade(student, &studentCnt, &testsCnt);				//Averages the given and stored values
	classAvg = classData(student, &studentCnt, &testsCnt);	//Averages all grade values: returns the average class grade
	classLetter = romanization(student, &studentCnt, &testsCnt, &classAvg);	//Finds the letter grade based on the grade averages and entire class average: returns the letter grade of the class' average
	printData(student, &studentCnt, &testsCnt, &classAvg, &classLetter);	//Prints all the data collected and processed


	//cycles through the arrays within the struct to delete them and prevent memory errors
	for (int index = 0; index < studentCnt; index++)
		delete[] student[index].testScores;
	delete[] student;	//deletes student array
	student = nullptr;

	return 0;
}

//Takes references of the struct and important array index values and reads to file to assign values to them
void fileRead(Student*& arr,int* row, int* col) {
	//open file
	ifstream inputFile;
	inputFile.open("data_students.txt");

	//store important array dimension values
	inputFile >> *row;
	inputFile >> *col;

	//create array for the amount of students with found important dimension value
	arr = new Student[*row];

	//create array for the amount of tests taken with founc important dimension value
	for (int scount = 0; scount < *row; scount++) {
		arr[scount].testScores = new int[*col];
		inputFile >> arr[scount].name;
		inputFile >> arr[scount].studentID;
		for (int tcount = 0; tcount < *col; tcount++) {
			inputFile >> arr[scount].testScores[tcount];
		}
	}

	//close file
	inputFile.close();

	//DEBUGGING FUNCTION: depends on global bool for testing output while making functions
	if (debugging) {

		cout << "Student count: " << *row << endl
			<< "Tests count: " << *col << endl;

		for (int scount = 0; scount < *row; scount++) {
			cout << arr[scount].name << " ";
			cout << arr[scount].studentID << "\t";
			for (int tcount = 0; tcount < *col; tcount++) {
				cout << arr[scount].testScores[tcount] << " ";
			}
			cout << endl;
		}
	}
}

//Averages the given and stored values
void testGrade(Student*& arr, int* row, int* col) {
	double totalGrade = 0;			//Holds the total grade of each student

	//cycles through each student's grades and finds their sum
	for (int student = 0; student < *row; student++) {
		for (int test = 0; test < *col; test++)
			totalGrade += arr[student].testScores[test];
		arr[student].grade = totalGrade / *col;
		totalGrade = 0;		//Reset to 0 to find the next student's average
	}

	//DEBUGGING FUNCTION: depends on global bool for testing output while making functions
	if (debugging) {
		cout << "\nAverage grade of each student: \n";
		for (int student = 0; student < *row; student++) {
			cout << arr[student].name << "\t\t";
			cout << right << setw(3) << arr[student].grade << "%" << endl;
		}
	}
}

//Averages all grade values: returns the average class grade
double classData(Student*& arr, int* row, int* col){
	double totalGrade = 0;
	double allAverage = 0;

	//cycles through each student's grades and finds their sum
	for (int student = 0; student < *row; student++) {
		for (int test = 0; test < *col; test++)
			totalGrade += arr[student].testScores[test];
	}
	
	//*row = total students, *col = grades per student, *row * *col = total class grades. total grade/ amount of grades = average of all grades
	allAverage = totalGrade / (*row * *col);

	//DEBUGGING FUNCTION: depends on global bool for testing output while making functions
	if (debugging) {
		cout << "\nAverage grade of entire class: " << allAverage << "\n";
	}

	//returns the class average
	return allAverage;
}

//Finds the letter grade based on the grade averages and entire class average: returns the letter grade of the class' average
char romanization(Student*& arr, int* row, int* col, double* classAvg) {
	double avg = 0;
	double cavg = *classAvg;
	char letterGrade = 'z';

	//letter assignment function from previous gradebook assignment
	for (int student = 0; student < *row; student++) {
		avg = arr[student].grade;
		if (avg >= 90 && avg <= 100)
			letterGrade = 'A';
		else if (avg >= 80 && avg < 90)
			letterGrade = 'B';
		else if (avg >= 70 && avg < 80)
			letterGrade = 'C';
		else if (avg >= 60 && avg < 70)
			letterGrade = 'D';
		else if (avg >= 0 && avg < 60)
			letterGrade = 'F';
		arr[student].gradeLetter = letterGrade;
	}

	//finds the lettergrade of the class average
	if (cavg >= 90 && cavg <= 100)
		letterGrade = 'A';
	else if (cavg >= 80 && cavg < 90)
		letterGrade = 'B';
	else if (cavg >= 70 && cavg < 80)
		letterGrade = 'C';
	else if (cavg >= 60 && cavg < 70)
		letterGrade = 'D';
	else if (cavg >= 0 && cavg < 60)
		letterGrade = 'F';

	//DEBUGGING FUNCTION: depends on global bool for testing output while making functions
	if (debugging) {
		cout << "\nLetter grade of each student: \n";
		for (int student = 0; student < *row; student++) {
			cout << arr[student].name << "\t\t";
			cout << arr[student].gradeLetter << endl;
		}

		cout << "\nLetter grade of entire class: " << letterGrade << endl;
	}

	//returns the letter grade conversion of the class average
	return letterGrade;
}

//Prints all the data collected and processed
void printData(Student*& arr, int* row, int* col, double* cavg, char* cltr) {
	cout << "In a class of " << *row << " students with " << *col << " tests taken thus far\n\n";
	cout << "Name:\tID#:\tGrade:\n";

	for (int student = 0; student < *row; student++) {
		cout << arr[student].name << "\t" << arr[student].studentID << "\t";
		cout << right << setw(3) << showpoint << setprecision(3) << arr[student].grade << "% " << arr[student].gradeLetter << endl;
	}

	cout << "\nAverage grade of entire class: " << right << setw(3) << *cavg << "% " << *cltr << endl;
}