
#include <iostream>
#include <string>
#include <bits/stdc++.h>
#include <unistd.h>

#define perblock 8
const long long BASE = 100000000;
#define blockLimit (BASE - 1)

using namespace std;

//////////////////////////////////////////////////////////////
// Big Integer Class (Stores number as blocks of 10^8)
//////////////////////////////////////////////////////////////

class Number
{
public:
    vector<int> num;
    bool ispositive;

public:

    // Convert decimal string into block representation
    vector<int> storage(string s)
    {
        int len=s.length();
        vector<int> ans;

        for(int i=len-1;i>=0;i=i-perblock)
        {
            int iCpy=i;
            int numPB=0;
            int dec=1;

            for(int j=0;j<perblock;j++)
            {
                if(iCpy>=0)
                {
                    numPB=numPB+(s[iCpy]-48)*dec;
                    dec=dec*10;
                }
                iCpy--;
            }

            ans.emplace_back(numPB);
        }

        return ans;
    }

    Number(string s,bool positive=true)
    {
        num=storage(s);
        ispositive=positive;
    }

    Number(vector<int>& n,bool positive=true)
    {
        num=n;
        ispositive=positive;
    }

    // Print big integer in normal decimal format
    void print()
    {
        int len=num.size();

        if(!ispositive)
            cout<<"-";

        for(int i=len-1;i>=0;i--)
        {
            int digits=0;
            int temp=num[i];

            if(temp==0)
                digits=1;

            while(temp>0)
            {
                temp=temp/10;
                digits++;
            }

            if(i<len-1)
            {
                int leadingZeros=perblock-digits;

                for(int j=0;j<leadingZeros;j++)
                    cout<<"0";
            }

            cout<<num[i];
        }

        cout<<endl<<endl;
    }
};

//////////////////////////////////////////////////////////////
// Magnitude Comparison
//////////////////////////////////////////////////////////////

bool isMagnitudeOfN1Greater(Number& n1,Number& n2)
{
    if(n1.num.size()>n2.num.size())
        return true;

    else if(n1.num.size()<n2.num.size())
        return false;

    else
    {
        int len=n1.num.size();

        for(int i=len-1;i>=0;i--)
        {
            if(n1.num[i]>n2.num[i])
                return true;

            else if(n1.num[i]<n2.num[i])
                return false;
        }

        return true;
    }
}

//////////////////////////////////////////////////////////////
// Subtraction
//////////////////////////////////////////////////////////////

vector<int> sub(Number& n1,Number& n2,bool* positive)
{
    Number* larger;
    Number* smaller;

    if(isMagnitudeOfN1Greater(n1,n2))
    {
        larger=&n1;
        smaller=&n2;
        *positive=n1.ispositive;
    }
    else
    {
        larger=&n2;
        smaller=&n1;
        *positive=!n2.ispositive;
    }

    int borrow=0;
    vector<int> ans;
    int len=larger->num.size();

    for(int i=0;i<len;i++)
    {
        int valL=larger->num[i];
        int valS=0;

        if(i<smaller->num.size())
            valS=smaller->num[i];

        int diff=valL-valS-borrow;

        if(diff<0)
        {
            diff=diff+(blockLimit+1);
            borrow=1;
        }
        else
        {
            borrow=0;
        }

        ans.emplace_back(diff);
    }

    while(ans.size()>1 && ans.back()==0)
        ans.pop_back();

    if(ans.size()==1 && ans[0]==0)
        *positive=true;

    return ans;
}

//////////////////////////////////////////////////////////////
// Addition
//////////////////////////////////////////////////////////////

vector<int> add(Number& n1,Number& n2,bool* positive)
{
    int carry=0;
    vector<int> ans;

    int anslength=n1.num.size();
    if(n2.num.size()>anslength)
        anslength=n2.num.size();

    if((n1.ispositive && n2.ispositive) || (!n1.ispositive && !n2.ispositive))
    {
        for(int i=0;i<anslength;i++)
        {
            int sum=0;
            int n1C=0;
            int n2C=0;

            if(i<=n1.num.size()-1)
                n1C=n1.num[i];

            if(i<=n2.num.size()-1)
                n2C=n2.num[i];

            sum=n1C+n2C+carry;

            if(sum>blockLimit)
            {
                sum=sum-(blockLimit+1);
                carry=1;
            }
            else
                carry=0;

            ans.emplace_back(sum);
        }

        if(carry==1)
            ans.emplace_back(1);

        if((n1.ispositive && n2.ispositive))
            *positive=true;
        else
            *positive=false;
    }
    else
    {
        ans=sub(n1,n2,positive);

        if(isMagnitudeOfN1Greater(n1,n2))
            *positive=n1.ispositive;

        else
            *positive=n2.ispositive;
    }

    return ans;
}

//////////////////////////////////////////////////////////////
// Wrapper for Addition and Subtraction
//////////////////////////////////////////////////////////////

vector<int> addORsub(Number& n1,Number& n2,bool* positive,bool addition)
{
    vector<int> ans;

    if(n1.ispositive && n2.ispositive && !addition)
        ans=sub(n1,n2,positive);

    else if(!n1.ispositive && !n2.ispositive && !addition)
        ans=sub(n1,n2,positive);

    else if(n1.ispositive && !n2.ispositive && !addition)
    {
        Number n2c(n2.num,true);
        ans=add(n1,n2c,positive);
    }

    else if(!n1.ispositive && n2.ispositive && !addition)
    {
        Number n2c(n2.num,false);
        ans=add(n1,n2c,positive);
    }

    else
        ans=add(n1,n2,positive);

    return ans;
}

//////////////////////////////////////////////////////////////
// Utility: Shift blocks left (multiply by BASE^m)
//////////////////////////////////////////////////////////////

vector<int> shiftLeft(vector<int> num,int m)
{
    if(num.size()==1 && num[0]==0)
        return num;

    vector<int> res(m,0);
    res.insert(res.end(),num.begin(),num.end());

    return res;
}

//////////////////////////////////////////////////////////////
// Base Case Multiplication
//////////////////////////////////////////////////////////////

vector<int> multsimple(vector<int>& n1,vector<int>& n2)
{
    vector<long long> temp(n1.size()+n2.size(),0);

    for(int i=0;i<n1.size();i++)
    {
        for(int j=0;j<n2.size();j++)
        {
            temp[i+j]=temp[i+j]+(long long)n1[i]*n2[j];
            temp[i+j+1]=temp[i+j+1]+temp[i+j]/BASE;
            temp[i+j]=temp[i+j]%BASE;
        }
    }

    vector<int> res;

    for(long long x:temp)
        res.push_back((int)x);

    while(res.size()>1 && res.back()==0)
        res.pop_back();

    return res;
}

//////////////////////////////////////////////////////////////
// Karatsuba Multiplication
//////////////////////////////////////////////////////////////

vector<int> karatsuba(vector<int> A,vector<int> B)
{
    int n=max(A.size(),B.size());

    if(n<=8)
        return multsimple(A,B);

    int m=(n+1)/2;

    int splitA=min((int)A.size(),m);
    int splitB=min((int)B.size(),m);

    vector<int> lowA(A.begin(),A.begin()+splitA);
    vector<int> highA(A.begin()+splitA,A.end());
    if(highA.empty()) highA={0};

    vector<int> lowB(B.begin(),B.begin()+splitB);
    vector<int> highB(B.begin()+splitB,B.end());
    if(highB.empty()) highB={0};

    vector<int> z0=karatsuba(lowA,lowB);
    vector<int> z2=karatsuba(highA,highB);

    bool p1,p2,p3,p4;

    Number nHighA(highA),nLowA(lowA),nHighB(highB),nLowB(lowB);

    vector<int> sumA=add(nHighA,nLowA,&p1);
    vector<int> sumB=add(nHighB,nLowB,&p2);

    vector<int> z1_raw=karatsuba(sumA,sumB);

    Number nZ1raw(z1_raw),nZ0(z0),nZ2(z2);

    vector<int> temp_sub=sub(nZ1raw,nZ0,&p3);
    Number nTempSub(temp_sub,p3);

    vector<int> z1=sub(nTempSub,nZ2,&p4);

    vector<int> res2=shiftLeft(z2,(2*m));
    vector<int> res1=shiftLeft(z1,m);

    bool pf1,pf2;

    Number nRes2(res2),nRes1(res1),nZ0_final(z0);

    vector<int> partial_sum=add(nRes2,nRes1,&pf1);
    Number nPartial(partial_sum,pf1);

    return add(nPartial,nZ0_final,&pf2);
}

//////////////////////////////////////////////////////////////
// Multiplication Wrapper
//////////////////////////////////////////////////////////////

vector<int> multiply(Number& n1,Number& n2,bool* positive)
{
    if(n1.ispositive==n2.ispositive)
        *positive=true;
    else
        *positive=false;

    if((n1.num.size()==1 && n1.num[0]==0) || (n2.num.size()==1 && n2.num[0]==0))
    {
        *positive=true;
        return {0};
    }

    return karatsuba(n1.num,n2.num);
}

//////////////////////////////////////////////////////////////
// Division (Binary Search)
//////////////////////////////////////////////////////////////

vector<int> divideMagnitude(vector<int> A,vector<int> B)
{
    if(B.size()==1 && B[0]==0) throw runtime_error("Division by zero");

    if(A.size()<B.size()) return {0};

    vector<int> quotient(A.size(),0);
    vector<int> remainder;

    for(int i=A.size()-1;i>=0;i--)
    {
        remainder.insert(remainder.begin(),A[i]);

        while(remainder.size()>1 && remainder.back()==0)  remainder.pop_back();

        long long low=0;
        long long high=blockLimit;
        long long best_q=0;
        
        vector<int> best_rem = remainder;
        Number r(remainder),b(B);

        while(low<=high)
        {
            long long mid=low+(high - low)/2;
            
            vector<int> midVec={(int)mid};
            Number nMid(midVec);
            
            bool dummySign;
            vector<int> prodVec=multiply(b, nMid, &dummySign);
            Number nProd(prodVec);

            if(isMagnitudeOfN1Greater(r,nProd))
            {
                best_q=mid;
                bool p_sub;
                best_rem=sub(r, nProd, &p_sub);
                low=mid + 1; // Try to find a larger quotient digit
            }
            else
            {
                high=mid - 1; // mid is too large
            }
        }

        quotient[i]=best_q;
        remainder=best_rem;
    }

    while(quotient.size()>1 && quotient.back()==0)  quotient.pop_back();

    return quotient;
}
//////////////////////////////////////////////////////////////
// Division Wrapper (handles sign)
//////////////////////////////////////////////////////////////

vector<int> divide(Number& n1,Number& n2,bool* positive)
{
    *positive=(n1.ispositive==n2.ispositive);

    vector<int> res=divideMagnitude(n1.num,n2.num);

    if(res.size()==1 && res[0]==0)
        *positive=true;

    return res;
}



//////////////////////////////////////////////////////////////
// Fixed-Point Decimal Wrapper (24 Decimal Places)
//////////////////////////////////////////////////////////////

class FixedPointNumber
{
public:
    Number internalNum;
    static const int SCALE_BLOCKS=3; // 3 blocks of 10^8 = 24 zeros of precision

    static string scaleUpString(string s)
    {
        string integerPart="";
        string fractionalPart="";
        bool inFraction=false;

        for(char c : s) 
        {
            if (c=='.') 
            {
                inFraction=true;
                continue;
            }
            if(!inFraction) integerPart+=c;
            else fractionalPart+=c;
        }

        // We need exactly 24 decimal places
        int targetLength=SCALE_BLOCKS*8; 
        
        if(fractionalPart.length()>targetLength) 
        {
            fractionalPart=fractionalPart.substr(0,targetLength);
        } 
        else 
        {
            while(fractionalPart.length()<targetLength) 
            {
                fractionalPart+="0";
            }
        }
        
        if(integerPart=="" || integerPart=="0") integerPart="";
        return integerPart+fractionalPart;
    }


    void print()
    {
        int len=internalNum.num.size();

        if(!internalNum.ispositive)  cout << "-";

        // --- Print Integer Part ---
        if(len<=SCALE_BLOCKS) 
        {
            cout << "0";
        } 
        else 
        {
            for(int i=len-1;i>=SCALE_BLOCKS;i--)
            {
                int digits=0;
                int temp=internalNum.num[i];

                if(temp==0)  digits = 1;

                int tempCpy=temp;
                while(tempCpy>0)
                {
                    tempCpy=tempCpy/10;
                    digits++;
                }
                if(i<len - 1)
                {
                    int leadingZeros=perblock-digits;
                    for(int j=0;j<leadingZeros;j++)  cout << "0";
                }

                cout << temp;
            }
        }

        cout << ".";

        // --- Print Fractional Part ---
        for(int i=SCALE_BLOCKS-1;i>=0;i--)
        {
            int digits=0;
            int temp=0;
            
            if(i<len)  temp = internalNum.num[i];

            if(temp==0) digits = 1;

            int tempCpy=temp;
            while(tempCpy>0)
            {
                tempCpy=tempCpy/10;
                digits++;
            }

            int leadingZeros=perblock-digits;
            for(int j=0;j<leadingZeros;j++) cout << "0";

            cout << temp;
        }
        cout << endl;
    }


    FixedPointNumber(string s,bool positive=true) : internalNum(scaleUpString(s),positive) {}
    FixedPointNumber(Number num) : internalNum(num) {}

    
    FixedPointNumber add(FixedPointNumber& other)
    {
        bool resSign;
        vector<int> resVec=addORsub(this->internalNum,other.internalNum,&resSign,true);
        return FixedPointNumber(Number(resVec,resSign));
    }


    FixedPointNumber sub(FixedPointNumber& other)
    {
        bool resSign;
        vector<int> resVec=addORsub(this->internalNum,other.internalNum,&resSign,false);
        return FixedPointNumber(Number(resVec,resSign));
    }


    FixedPointNumber multiplyFixed(FixedPointNumber& other)
    {
        bool resSign;
        vector<int> prodVec=multiply(this->internalNum,other.internalNum,&resSign);

    
        if(prodVec.size()<=SCALE_BLOCKS) 
        {
            prodVec={0};
        } 
        else 
        {
            prodVec.erase(prodVec.begin(),prodVec.begin()+SCALE_BLOCKS);
        }

        return FixedPointNumber(Number(prodVec,resSign));
    }


    FixedPointNumber divideFixed(FixedPointNumber& other)
    {

        vector<int> scaledNum=shiftLeft(this->internalNum.num,SCALE_BLOCKS);
        Number scaledNumerator(scaledNum,this->internalNum.ispositive);
        
        bool resSign;
        vector<int> divVec=divide(scaledNumerator,other.internalNum,&resSign);
        
        return FixedPointNumber(Number(divVec,resSign));
    }
};


//////////////////////////////////////////////////////////////
// Structs for Reaction Events and Definitions
//////////////////////////////////////////////////////////////

struct ReactionEvent {  
    int reactionID;              
    FixedPointNumber timeToOccur; 
};

struct CompareEvent {  // custom comparator for priority queue
    bool operator()(const ReactionEvent& e1, const ReactionEvent& e2) const
    {
        Number n1=e1.timeToOccur.internalNum;
        Number n2=e2.timeToOccur.internalNum;
        
        if(n1.num.size()>n2.num.size()) return true;
        if(n1.num.size()<n2.num.size()) return false;
        
        for(int i=n1.num.size()-1;i>=0;i--) 
        {
            if(n1.num[i]>n2.num[i]) return true;
            if(n1.num[i]<n2.num[i]) return false;
        }
        return false; // They are exactly equal
    }
};


struct ReactionDef {
    int id;
    FixedPointNumber rate;
    vector<string> reactants; // Molecules consumed
    vector<string> products;  // Molecules created
    
    ReactionDef(int i,string r) : id(i),rate(r, true) {}
};



//////////////////////////////////////////////////////////////
// Main Program
//////////////////////////////////////////////////////////////

int main()
{
    cout << "====================================================\n";
    cout << " Dynamic High-Performance Kinetics Engine \n";
    cout << " Arbitrary Precision Memory Architecture \n";
    cout << "====================================================\n\n";

    map<string,FixedPointNumber> molecules;
    vector<ReactionDef> systemReactions;
    FixedPointNumber one("1.0",true);

    int numMolecules;
    cout << "How many unique molecules are in the system? ";
    cin >> numMolecules;

    for(int i=0;i<numMolecules;i++) 
    {
        string name,count;
        cout << "Enter Molecule " << i+1 << " Name (e.g., A): ";
        cin >> name;
        cout << "Enter initial count for " << name << " (e.g., 1000.0): ";
        cin >> count;
        
        molecules.insert({name, FixedPointNumber(count, true)});
    }

    int numReactions;
    cout << "\nHow many reactions are in the system? ";
    cin >> numReactions;

    for(int i=0;i<numReactions;i++) 
    {
        string rate;
        cout << "\n--- Defining Reaction " << i + 1 << " ---\n";
        cout << "Enter Reaction Rate (e.g., 0.000000085): ";
        cin >> rate;
        
        ReactionDef currentRxn(i+1,rate);

        int numReactants,numProducts;
        cout << "How many Reactants (consumed)? ";
        cin >> numReactants;
        for(int j=0;j<numReactants;j++) 
        {
            string rName;
            cout << "  Reactant " << j+1 << " Name: ";
            cin >> rName;
            currentRxn.reactants.push_back(rName);
        }

        cout << "How many Products (created)? ";
        cin >> numProducts;
        for(int j=0;j<numProducts;j++) 
        {
            string pName;
            cout << "  Product " << j+1 << " Name: ";
            cin >> pName;
            currentRxn.products.push_back(pName);
        }

        systemReactions.push_back(currentRxn);
    }

    int steps;
    cout << "\nEnter number of kinetic steps to simulate: ";
    cin >> steps;

    cout << "\n[System] Compiling parameters and starting simulation...\n";
    cout << "----------------------------------------------------\n";

    FixedPointNumber currentTime("0.0",true);

    for(int step=1;step<=steps;step++) 
    {
        priority_queue<ReactionEvent, vector<ReactionEvent>,CompareEvent> eventQueue;

        for(ReactionDef& rxn : systemReactions) 
        {
            FixedPointNumber propensity("1.0",true);
            bool canReact = true;

            for(string& rName : rxn.reactants) 
            {
                auto it=molecules.find(rName);
                if(it!=molecules.end()) 
                {
                    propensity=propensity.multiplyFixed(it->second);
                    
                    if(it->second.internalNum.num.size()==1 && it->second.internalNum.num[0]==0) 
                    {
                        canReact=false;
                    }
                }
            }
            propensity = propensity.multiplyFixed(rxn.rate);

            if(propensity.internalNum.num.size()==1 && propensity.internalNum.num[0]==0) 
            {
                canReact=false;
            }

            if(canReact) 
            {
                FixedPointNumber timeToEvent=one.divideFixed(propensity);
                eventQueue.push({rxn.id,timeToEvent});
            }
        }

        if(eventQueue.empty()) 
        {
            cout << "\n[System] All reactions stopped. System reached equilibrium.\n";
            break;
        }

        ReactionEvent nextEvent=eventQueue.top();
        
        currentTime = currentTime.add(nextEvent.timeToOccur);
        
        cout << "Step " << step << ": \n";
        cout << "Reaction " << nextEvent.reactionID << " fired. \n";
        cout << "Time elapsed for this reaction: ";
        nextEvent.timeToOccur.print();
        cout << "Global Simulation Clock: ";
        currentTime.print();

        ReactionDef& winningRxn=systemReactions[nextEvent.reactionID-1];
        
        for(string& rName : winningRxn.reactants) 
        {
            auto it=molecules.find(rName);
            if(it!=molecules.end()) 
            {
                it->second=it->second.sub(one);
            }
        }
        for(string& pName : winningRxn.products) 
        {
            auto it=molecules.find(pName);
            if(it!=molecules.end()) 
            {
                it->second=it->second.add(one);
            }
        }

        cout << "Current State:\n";
        for(auto& pair : molecules) 
        {
            cout << "  " << pair.first << ": ";
            pair.second.print();
        }
        cout << "----------------------------------------------------\n";
        sleep(1);
    }

    cout << "\nSimulation Complete.\n";
    return 0;
}