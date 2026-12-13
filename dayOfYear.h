// 2. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 추가
// -print함수를 가상으로 
// -가상소멸자

// 3. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경

#pragma once
#include <iostream>
#include "myException.h"

namespace JungYunchae2649114
{
    const int daysInMonth[13]{0,31,28,31,30,31,30,31,31,30,31,30,31};    
    class dayOfYear
    {
    protected:
        int month; 
        int day;  
        void testMonth() 
        {
            if (month < 1 || month > 12)
                throw myException{"Invalid month\n"};
        }
        void testDay()
        {
            if (day < 1 || day > daysInMonth[month])
                throw myException{"Invalid day\n"};
        }
        void updateDay()
        {
            int maxDay{daysInMonth[month]};
            while (day > maxDay)
            {
                day -= maxDay; month += 1;
                if (month > 12) month = 1;
                maxDay = daysInMonth[month];
            }
        }
    public:
        dayOfYear(int m = 1, int d = 1):month{m}, day{d} 
        {
            testMonth();
            testDay();
        }

        void input(std::istream& is = std::cin)
        {
            std::cout << "Enter month: ";
            is >> month; testMonth();
            std::cout << "Enter day: ";
            is >> day; testDay();
        }
        friend std::istream& operator>>(std::istream& is, dayOfYear& d)
        {
            d.input(is);
            return is;            
        }
        void setMonth(int m) {month = m; testMonth();}
        void setDay(int d) {day = d; testDay();}

        virtual void print(std::ostream& os = std::cout) const
        {
            switch(month)
            {
            case 1: os << "Jan. "; break;
            case 2: os << "Feb. "; break;
            case 3: os << "Mar. "; break;
            case 4: os << "Apr. "; break;
            case 5: os << "May. "; break;
            case 6: os << "Jun. "; break;
            case 7: os << "Jul. "; break;
            case 8: os << "Aug. "; break;
            case 9: os << "Sep. "; break;
            case 10: os << "Oct. "; break;
            case 11: os << "Nov. "; break;
            case 12: os << "Dec. "; break;
            } 
            os.fill('0'); os.width(2);
            os << day << "\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const dayOfYear& d)
        {
            d.print(os);
            return os;
        }
        int getMonth() const {return month;}
        int getDay() const {return day;}

        dayOfYear& operator++() 
        {
            ++day; updateDay();            
            return *this;
        }
        dayOfYear operator++(int)
        {   
            dayOfYear temp;
            temp = *this;
            ++*this;   
            return temp;
        }
        dayOfYear& operator+=(int d)
        {
            day += d; updateDay();
            return *this;
        }
        friend bool operator==(const dayOfYear& d1, const dayOfYear& d2)
        {
            return d1.month == d2.month && d1.day == d2.day;
        }

        dayOfYear operator+(int a)
        {
            *this += a;
            return *this;
        }

        virtual ~dayOfYear() {} //base 클래스의 경우 소멸자를 가상으로 만들어두는 것이 좋다. derived의 소멸자 호출을 보장
    };

}