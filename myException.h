// [실습14]

// 2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의합니다. 
// 예외클래스는 std::exception을 공개적으로 상속합니다. 
// private 멤버변수 std::string형
// public
// -생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
// -const get 접근함수: std::string형 멤버변수를 리턴

// 3. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경

// 4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경

// 5. main.cpp: 테스트파일
// -try구문안에 객체를 입력받고, 출력하는 테스트를 해보기 
// -catch구문에서는 예외클래스를 잡습니다. 
// cerr을 이용해 메시지를 콘솔창으로 출력합니다. 
#pragma once
#include <exception>
#include <string>

namespace JungYunchae2649114
{   //예외유형: 클래스도 가능
    class myException : public std::exception //표준 exception 상속 //기본은 private
    {
        std::string message;
    public:
        myException(const std::string& m = "exception message") : message{m} {} //객체는 const &
        const std::string& getMessage() const { return message; } //const &
    };
}