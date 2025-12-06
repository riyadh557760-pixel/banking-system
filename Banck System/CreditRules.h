#pragma once

#include<iostream>
using namespace std;


class CreditRules
{


public:


    virtual bool CheckDebtBurdenRatio(double monthlyIncome, double monthlyObligations) const = 0;

   
    virtual bool CheckAgeEligibility(short age) const = 0;

    
    virtual bool CheckEmploymentStatus(const string& jobType, short yearsOfExperience) const = 0;

    
    virtual bool CheckCreditHistory(short creditScore) const = 0;

   
    virtual double CalculateLoanAmount(double monthlyIncome, double obligations, double interestRate) const = 0;

};

