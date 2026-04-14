#include <bits/stdc++.h>
using namespace std;

static const int MONTH_DAYS_COMMON[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

class Date {
private:
    int _year;
    int _month;
    int _day;

    static bool isLeap(int y){
        if(y%400==0) return true;
        if(y%100==0) return false;
        return y%4==0;
    }

    static int mdays(int y, int m){
        if(m==2) return MONTH_DAYS_COMMON[2] + (isLeap(y)?1:0);
        return MONTH_DAYS_COMMON[m];
    }

    static bool valid(int y,int m,int d){
        if(y<1900 || y>2030) return false;
        if(m<1 || m>12) return false;
        if(d<1 || d>mdays(y,m)) return false;
        return true;
    }

    static int toSerial(int y,int m,int d){
        int days = 0;
        for(int yy=1900; yy<y; ++yy){
            days += 365 + (isLeap(yy)?1:0);
        }
        for(int mm=1; mm<m; ++mm){
            days += mdays(y, mm);
        }
        days += (d-1);
        return days;
    }

    static void fromSerial(int s, int &y, int &m, int &d){
        if(s < 0) s = 0; // clamp to 1900-01-01 minimum
        y = 1900;
        while(true){
            int yd = 365 + (isLeap(y)?1:0);
            if(s >= yd){ s -= yd; ++y; } else break;
        }
        m = 1;
        while(true){
            int md = mdays(y,m);
            if(s >= md){ s -= md; ++m; } else break;
        }
        d = s + 1;
    }

public:
    Date(): _year(1900), _month(1), _day(1) {}
    Date(int y,int m,int d){
        if(valid(y,m,d)){ _year=y; _month=m; _day=d; }
        else { _year=1900; _month=1; _day=1; }
    }

    Date& operator++(){
        int s = toSerial(_year,_month,_day);
        ++s; fromSerial(s,_year,_month,_day); return *this;
    }
    Date operator++(int){ Date tmp=*this; ++(*this); return tmp; }
    Date& operator--(){
        int s = toSerial(_year,_month,_day);
        --s; fromSerial(s,_year,_month,_day); return *this;
    }
    Date operator--(int){ Date tmp=*this; --(*this); return tmp; }

    Date operator+(int days) const{
        int s = toSerial(_year,_month,_day) + days;
        int y,m,d; fromSerial(s,y,m,d); return Date(y,m,d);
    }
    Date operator-(int days) const{
        int s = toSerial(_year,_month,_day) - days;
        int y,m,d; fromSerial(s,y,m,d); return Date(y,m,d);
    }

    int operator-(const Date& other) const{
        int a = toSerial(_year,_month,_day);
        int b = toSerial(other._year,other._month,other._day);
        return abs(a-b);
    }

    bool operator<(const Date& other) const{
        if(_year != other._year) return _year < other._year;
        if(_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    friend ostream& operator<<(ostream& os, const Date& dt){
        os << dt._year << '-' << dt._month << '-' << dt._day; return os;
    }

    void out() const{ cout << _year << '-' << _month << '-' << _day << '\n'; }
};

static void Test(){
    int op; if(!(cin>>op)) return; int yy,mm,dd;
    if(op==1 || op==0){
        Date d0; Date d1(2000,2,29); Date d2(1900,2,29);
        cout<<d0<<"\n"; cout<<d1<<"\n"; cout<<d2<<"\n";
    }
    if(op==2 || op==0){
        cin>>yy>>mm>>dd; Date d0(yy,mm,dd);
        for(int i=0;i<5;++i) cout<<++d0<<"\n";
        for(int i=0;i<5;++i) cout<<d0++<<"\n";
        for(int i=0;i<5;++i) cout<<d0--<<"\n";
        for(int i=0;i<2;++i) cout<<--d0<<"\n";
        cout<<d0<<"\n";
    }
    if(op==3 || op==0){
        cin>>yy>>mm>>dd; Date d0(yy,mm,dd);
        cout<<(d0+100)<<"\n"; cout<<(d0-1000)<<"\n";
    }
    if(op==4 || op==0){
        cin>>yy>>mm>>dd; Date d0(yy,mm,dd); Date d1(2020,12,21);
        cout<<(d0<d1)<<"\n";
    }
    if(op==5 || op==0){
        cin>>yy>>mm>>dd; Date d0(yy,mm,dd); Date d1(1912,6,23);
        cout<<(d0-d1)<<"\n";
    }
}

int main(){ ios::sync_with_stdio(false); cin.tie(nullptr); Test(); return 0; }
