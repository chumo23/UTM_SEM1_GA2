#include <iostream>
#include <cmath>
#include <string>
#include <cctype>
using namespace std;
#include<iomanip>
//function prototyped 
void WeightScoreCalculator(int&, double&, double&, double&, int& , string&, double&);
void gpaEstimator(int&, int&, double&, double&, bool&);
void dataSummary(int, double, double, double, int, string, double,int, int, double, double, bool);
void targetMarkPlanner();
string scoreToGrade(double);
double scoreToGradePoints(double);
int main (){
    int courseCount=0 ,passCount=0;
    double sumScore=0.0,highest=0.0,lowest=0.0,lastScore=0;
    string lastCourse = "";
    int subjectCount=0 ,totalCredit=0;
    double totalQuality=0.0,gpa=0.0;
    bool gpaDone=false;
    //variable used for menu 
    int repeat = 1; 
    char response ; 
       int service ; 
    while(repeat==1 ){
        
    cout << "Welcome to MyElearn Assistant System " <<endl; 
    cout << "1. Weighted Score Calculator" << endl;
    cout << "2. GPA Estimator" << endl;
    cout << "3. Data Summary Generator" << endl;
    cout << "4. Target Mark Planner" << endl;
    cout << "Please choose a service (1-4): ";
        

    cin >> service ;
    if (!(cin)){
        cout <<"Please enter a valid output (1-4) " <<endl;
        cin.clear();
        cin.ignore(999,'\n');
    } 
    else {  
        cin.ignore(999,'\n');      
        switch(service){
            case 1 :{
                
                
                WeightScoreCalculator(courseCount,sumScore,highest,lowest,passCount,lastCourse,lastScore);
                break;
            }
            case 2 : {
                
                gpaEstimator(subjectCount,totalCredit,totalQuality,gpa,gpaDone);
                break;
            }
            case 3 : {
                dataSummary(courseCount,sumScore,highest,lowest,passCount,lastCourse,lastScore,subjectCount,totalCredit,totalQuality,gpa,gpaDone);
                break;
            }
            case 4 : {
                targetMarkPlanner();
                break;
            }
            default:
                cout<< "Please enter a valid input !!" <<endl ;

        }
    }
    int i=0 ;
    while (i == 0){

    
    cout << "Do you need another service (Y/N): " <<endl; 
    cin >> response ;
    cin.ignore(999,'\n');
    if (!cin){
        cout <<"Please enter a valid output !! " <<endl;
        cin.clear();
        cin.ignore(999,'\n');
    }
    else{
        if (toupper(response) == 'Y'){
            repeat =1 ;
            i=1;
        }
        else {
            repeat = 0;
            i=1 ; 
        }
    }
}
    }
}

//function definition 

void WeightScoreCalculator(int& courseCount,double& sumScore,double& highest,double& lowest,int& passCount,string& lastCourse,double& lastScore)
{
    string coursename = "";
    while(coursename == ""){
        cout <<"Please enter your course name : "<<endl ;

        getline(cin, coursename);
    }
        int component_amount ;
        cout << "Please enter the component amount of this course(1-10)" <<endl;
        cin >> component_amount ;
        while (!(cin) || component_amount < 1 || component_amount > 10){
            cout << "Invalid input. Enter a whole number from 1 to 10." << endl;
        cin.clear();
        cin.ignore(999,'\n');
        cin >> component_amount;
    }
    cin.ignore(999,'\n'); 
        double total = 0, totalWeight = 0; bool WeightOk = false ;
        while(WeightOk == false){
            total = 0 ;
            totalWeight =0 ; 
            //
            for ( int count =1; count <= component_amount;count++ ){
                string componentName = "";
                while(componentName==""){
                    cout << "  Please enter the component name : ";
                getline(cin, componentName);
                } 
                double componentMark;
                cout << "Please enter your marks : (0-100)" <<endl ;
                cin >> componentMark;
                while (!(cin) || componentMark < 0 || componentMark > 100){
                    cout << "  Invalid input. Enter a number from 0 to 100."
                     << endl;
                cin.clear();
                cin.ignore(999,'\n');
                cin >> componentMark;
                
            }
            cin.ignore(999,'\n');
            double componentWeight;
            cout << "  Weightage (%): ";
            cin >> componentWeight;
             while (!(cin) || componentWeight < 0 ||componentWeight > 100){
                cout << "  Invalid input. Enter a number from 0 to 100." <<endl;
                 cin.clear();
                cin.ignore(999,'\n');
                cin >> componentWeight;
        }
        cin.ignore(999,'\n');
        double contribution = componentMark/100 * componentWeight ; 
        total = total + contribution ;
        totalWeight = totalWeight + componentWeight ; 
        cout << "Component : " << componentName << "Contribution :" << contribution <<endl;
    }
    //
        if (totalWeight >= 99.99 && totalWeight <=100.01){
            WeightOk = true;

        }
        else{
             cout << "Total weightage must be exactly 100%.Please enter thr new weightage again . " <<endl;
        }
    }
    cout << "Course : " << coursename << endl;
    cout <<"Total : " << total <<endl;
    cout << "Grade : " << scoreToGrade(total) <<endl;
    cout << "GradePoint" << scoreToGradePoints(total) <<endl;
       if (round(total) >= 40.0){
        cout<< "Status" << ": PASS" << endl;
    }
    else {
        
        cout << "Status" << ": FAIL" << endl;
    }

    if (round(total) >= 80.0){
        cout << "Excellent! Keep up the great work." << endl;
    }
    else if (round(total) >= 65.0){
        cout << "Good job. You are doing well." << endl;
    }
    else if (round(total) >= 50.0){
        cout << "Pass. There is room to improve." << endl;
    }
    else if (round(total) >= 40.0){
        cout << "Weak pass. Consider extra revision." << endl;
    }
    else {
        cout << "At risk. Please seek help from your lecturer." << endl;
    }

    if (courseCount == 0 || total > highest){
         highest = total;
    }
    if (courseCount == 0 || total < lowest){
            lowest = total;
    }
    if (total >= 40.0){
        passCount = passCount + 1;
    }
    sumScore = sumScore + total;
    courseCount = courseCount + 1;
    lastCourse = coursename; 
    lastScore = total;

    cout << "(Result saved to Data Summary.)" << endl;
} 
 
void gpaEstimator(int& subjectCount,int& totalCredit,double& totalQuality,double& gpa,bool& gpaDone){
    int amount_of_subject;
    cout << "Please enter the amount of subject you have : (1-20)" <<endl;
    cin >> amount_of_subject;
    while (!(cin) || amount_of_subject < 1 || amount_of_subject > 20){
        cout << "Invalid input.Please enter a whole number from 1 to 20." << endl;
        cin.clear();
        cin.ignore(999,'\n');
        cin >> amount_of_subject;
    }
    cin.ignore(999,'\n');
    totalQuality = 0; 
    totalCredit = 0; 
      
    for (int i = 1 ; i <= amount_of_subject ; i ++ ){
        string subject ="";
        while (subject == "") {
            cout << " Subject name: ";
            getline(cin, subject);
        }   
    
    string grade;double gradePoint = 0;
    bool valid = false;
    while(valid == false){
        cout << "Please enter your grade : " <<endl;
        getline(cin,grade);
    
            valid = true;
            
            if (grade == "A+" || grade == "a+"){
                gradePoint = 4.00;
                grade = "A+";
        }
            else if (grade == "A" || grade == "a"){
                gradePoint = 4.00;
                grade = "A";
            }
            else if (grade == "A-" ||  grade == "a-"){
                gradePoint = 3.67;
                grade = "A-";
            }
            else if (grade == "B+" ||  grade == "b+"){
                gradePoint = 3.33;
                grade = "B+";
            }
            else if (grade == "B" ||grade == "b"){
                gradePoint = 3.00; 
                grade = "B";
            }
            else if (grade == "B-" || grade == "b-"){
                gradePoint = 2.67;
                grade = "B-";
            }
            else if (grade == "C+"||grade == "c+"){
                gradePoint = 2.33;
                grade = "C+";
            }
            else if (grade == "C" || grade == "c"){
                gradePoint = 2.00;
                grade = "C";
            }
            else if (grade == "C-" || grade == "c-"){
                
                
                gradePoint = 1.67;
                grade = "C-";
            }
            else if (grade == "D+" || grade == "d+"){
                gradePoint = 1.33;
                grade = "D+";
            }
            else if (grade == "D" || grade == "d"){
                gradePoint = 1.00;
                grade = "D";
            }
            else if (grade == "D-" || grade == "d-"){
                
                gradePoint = 0.67;
                grade = "D-";
            }
            else if (grade == "E" || grade == "e"){
                gradePoint = 0.00;
                grade = "E";
            }
            else {
                valid = false;
                cout << "  Invalid grade.Make sure the grade is enter in form of :(A,A+...)"<< endl;
            }
        }
            int creditHours;
            cout << "Please enter the credit hours : " <<endl;
            cin >> creditHours ;
            while(!(cin) || creditHours < 1 || creditHours > 6){
                cout << "Invalid input. Enter a whole number from 1 to 6." << endl;
                cin.clear();
                cin.ignore(999,'\n');
                cin >> creditHours;
            }
            cin.ignore(999,'\n');
            double qualityPoint = creditHours * gradePoint;
            totalCredit = totalCredit + creditHours;
            totalQuality = totalQuality + qualityPoint;
            cout << "Subject : " << subject << " Grade" << grade << "Grade Points : " << gradePoint << "Credit Hours :" << creditHours << "Quality Points: " << qualityPoint <<endl ; 
             
        
        }
        gpa = totalQuality / totalCredit;
        subjectCount = amount_of_subject;
        gpaDone = true;
        cout << "Subject" <<subjectCount <<endl;
        cout << "Total credit hours : " << totalCredit<<endl ;
        cout << " Total Quality Points : " << totalQuality <<endl ;
        cout << "GPA" << gpa << endl;
        string standing ;
        if (gpa >=3.67){
            standing = "Excellent" ;

        }
        else if (gpa >=3.00){
            standing = "Very Good" ;
        }
        else if (gpa >= 2.50){
            standing = "Good" ;

        }
        else if (gpa >=2.00 ){
            standing = "Satisfactory";

        }
        else{
            standing = "Probation risk,needs improvement" ;
        }
        cout << "Standing" << standing <<endl;
};
void dataSummary(int courseCount,double sumScore,double highest,double lowest,int passCount,string lastCourse,double lastScore,int subjectCount,int totalCredit,double totalQuality,double gpa,bool gpaDone){
    if (courseCount == 0 && gpaDone == false){
        cout << " No results yet. Use option 1 or 2 first." << endl;
        return;
    }
    if (courseCount == 0){
        cout << " Not calculated yet" << endl;
    }
    else{
        double average = sumScore / courseCount;
        cout << "Item         Score         Grade       Points" <<endl;
        cout << "Latest course     " << lastScore << "     " << scoreToGrade(lastScore) << "     "<< scoreToGradePoints(lastScore) << endl;
        cout << "Average score     " << average << "     "<< scoreToGrade(average) << "     "<< scoreToGradePoints(average) << endl;
        cout << "Highest score     " << highest << "     "<< scoreToGrade(highest) << "     "<< scoreToGradePoints(highest) << endl;
        cout << "Lowest score      " << lowest << "   "<< scoreToGrade(lowest) << "     "<< scoreToGradePoints(lowest) << endl;
        cout << "Latest course name: " << lastCourse << endl;

        cout << "Courses calculated: " << courseCount << endl;
        cout << "Courses passed: " << passCount << "/" << courseCount << endl;
        
    } 
    cout << "Latest GPA calculation : " <<endl;
        if ( (gpaDone == false)){
        cout << "   (not calculated yet)" << endl;
    }else{
        cout << "Subject" << subjectCount  <<endl;
        cout << "Total credit  hours : " << totalCredit<<endl ;
        cout << " Total Quality Points : " << totalQuality <<endl ;
        cout << "GPA" << gpa << endl;
        string standing ;
        if (gpa >=3.67){
            standing = "Excellent" ;

        }
        else if (gpa >=3.00){
            standing = "Very Good" ;
        }
        else if (gpa >= 2.50){
            standing = "Good" ;

        }
        else if (gpa >=2.00 ){
            standing = "Satisfactory";

        }
        else{
            standing = "Probation risk,needs improvement" ;
        }
        cout << "Standing" << standing <<endl;

    }


    };
void targetMarkPlanner(){
    int completed_amount; 

    cout << "Components already completed (1-9): ";
    cin >> completed_amount;


    while (!(cin) ||completed_amount < 1 || completed_amount > 9){
        cout << "Invalid input. Enter a whole number from 1 to 9." << endl;
        cin.clear();
        cin.ignore(999,'\n');
        cin >> completed_amount;
    }
    cin.ignore(999,'\n');
   double earned = 0 ,usedWeight=0;

   for (int i = 1 ;i<= completed_amount;i++ ){ 
        string componentName = "";
        while (componentName == ""){
            cout << "  Name of this component : ";
            getline(cin, componentName);
        }
        double componentMark;
        cout << "  Marks: ";
        cin >> componentMark;
        
        while (!(cin) ||componentMark < 0 || componentMark > 100){
            cout << "  Invalid input. Enter a number from 0 to 100." << endl;
            cin.clear();
            cin.ignore(999,'\n');
            cin >> componentMark;
        }
        cin.ignore(999,'\n');
        double componentWeight;
        cout << "  Weightage (%): ";
        cin >> componentWeight;
        while (!(cin) ||componentWeight < 0 ||componentWeight > 100 - usedWeight){
            cout << "  Invalid input. Enter a number from 0 to " << 100- usedWeight << endl;
            cin.clear();
            cin.ignore(999,'\n');
            cin >> componentWeight;
    
        }
            cin.ignore(999,'\n');
    
           earned = earned + (componentMark /100 * componentWeight );
           usedWeight = usedWeight + componentWeight; 
    }
            
        double remaining =  100 - usedWeight;
        cout << "Marks secured so far  :" << earned <<"\n" << usedWeight <<endl;
        cout << " remaining weightage : " << remaining << endl;
        if (remaining <= 0){
        cout << "All assessments are complete. Final score : " << earned
             << " (" << scoreToGrade(earned) << ")" << endl;
        return;
    }
    string grade ;
    int minMark = 0;
    for (int row = 0; row<12 ;row++ ){
        switch(row){
            case 0 : {
                grade = "A+";
                minMark=90;
                break;
            }
            case 1 : {
                grade = "A";
                minMark=80;
                break;
            }
            case 2 : {
                grade = "A-";
                minMark=75;
                break;
            }
            case 3 : {
                grade = "B+";
                minMark=70;
                break;
            }
            case 4 : {
                grade = "B";
                minMark=65;
                break;
            }
            case 5 : {
                grade = "B-";
                minMark=60;
                break;
            }
            case 6 : {
                grade = "C+";
                minMark=55;
                break;
            }
            case 7 : {
                grade = "C";
                minMark=50;
                break;
            }
            case 8 : {
                grade = "C-";
                minMark=45;
                break;
            }
            case 9 : {
                grade = "D+";
                minMark=40;
                break;
            }
            case 10 : {
                grade = "D";
                minMark=35;
                break;
            }
            case 11 : {
                grade = "D-";
                minMark=30;
            }
                break;
            }
           
            double target = minMark - 0.5;
        double needed = (target - earned)/ remaining * 100 ;
        

         cout << "Your target grade" << grade << "Minimum Marks : " <<minMark;
         if ( needed <= 0){
            cout <<"already secured"<<endl;

            
         }
         else if (needed >100){
            cout<< "not archievable"<<endl; }
         else {
            cout << "Need: " <<needed <<endl;

         }
             
        }
            double passNeeded = (40 - 0.5 - earned)/remaining *100;
        if (passNeeded <= 0){
             cout << "Advice : You have already secured a pass. Aim higher!"<< endl;
        }  
        else if (passNeeded <= 50){
            cout << "Advice : A pass is well within reach. Keep revising steadily."<<endl;
        }
            else if (passNeeded <= 100){
            cout << "Advice : You need " <<passNeeded <<"%" <<"on the remaining work to pass.Plan extra study time."<<endl;
}
else {
    cout << "Advice : A pass is no longer possible on marks alone.Please talk to your lecturer." <<endl;
} 




    }





string scoreToGrade(double score){
    int roundedscore = round(score);
    if (roundedscore >= 90)
          return "A+";
    else if (roundedscore >= 80) {
    return "A";
    }
    else if (roundedscore >= 75) {
    return "A-";}
    else if (roundedscore >= 70) {
    return "B+";}
    else if (roundedscore >= 65) {
    return "B";}
    else if (roundedscore >= 60){
    return "B-";}
    else if (roundedscore >= 55) {
    return "C+";}
    else if (roundedscore >= 50) {
    return "C";}
    else if (roundedscore >= 45){
    return "C-";}
    else if (roundedscore >= 40) {
        return "D+";}
    else if (roundedscore >= 35) {
        return "D";}
    else if (roundedscore >= 30) {
    return "D-";}
    else{                    
        return "E";}
}



double scoreToGradePoints(double score){
    int roundedscore = round(score);
    if (roundedscore >= 90) {
        return 4.00;
    }
    else if (roundedscore >= 80) {
        return 4.00;
    }
    else if (roundedscore >= 75) {
        return 3.67;}
    else if (roundedscore >= 70) {
        return 3.33;}
    else if (roundedscore >= 65) {
        return 3.00;}
    else if (roundedscore >= 60) {
        return 2.67;}
    else if (roundedscore >= 55) {
        return 2.33;}
    else if (roundedscore >= 50) {
        return 2.00;}
    else if (roundedscore >= 45) {
        return 1.67;
    }
    else if (roundedscore >= 40) {
        return 1.33;}
    else if (roundedscore >= 35) {
        return 1.00;}
    else if (roundedscore >= 30) {
        return 0.67;}
    else {
        return 0.00;}
}