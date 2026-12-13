// 3. 클래스3.h: 지난 실습에서 만든 클래스를 이용
// -print함수를 가상으로 

// 4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경

#pragma once
#include "dayOfYear.h"

namespace JungYunchae2649114
{
    class date : public dayOfYear
    {
        int year;
        void testYear()
        {
            if ( year <= 0 ) throw myException {"Invalid year.\n"};
        }

    public:
        date(int y = 2000, int m = 1, int d = 1) : dayOfYear{m, d}, year{y} { testYear(); }

        int getYear() const { return year; }
        void setYear(int y) { year = y; testYear(); }

        void print(std::ostream& os = std::cout) const override //가상 표기하지 않아도 가상함수
        {
            os.width(4); os << year << ", ";
            dayOfYear::print(os);
        }

        friend std::ostream& operator<< (std::ostream& os, const date& d)
        {
            d.print(os);
            return os;
        }

        friend std::istream& operator>> (std::istream& is, date& d)
        {
            std::cout << "Enter year: ";
            is >> d.year; d.testYear();
            d.input(is); //is >> static_cast<dayOfYear&>(d);
            return is;
        }
    };
}