// [실습13]
// 1. 본인이름학번의 네임스페이스
// -본인이름학번 네임스페이스 예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500
// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.
// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }
// -네임스페이스 지정자 예: std::cout << "Enter your id: ";

// 2. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 추가
// -print함수를 가상으로 
// -가상소멸자

// 3. 클래스3.h: 지난 실습에서 만든 클래스를 이용
// -print함수를 가상으로 

// 4. main.cpp: 테스트
// -slicing problem
// 클래스3 객체를 원하는 값으로 초기화하여 선언한 후 print함수 호출
// 클래스1 객체를 클래스3 객체로 초기화하여 선언한 후 print함수 호출
// -slicing problem defeated (pointer)
// 클래스3 객체를 가리키는 포인터변수 선언한 후 print함수 호출
// 클래스1을 가리키는 포인터변수를 선언, 클래스3 객체를 가리키는 포인터변수를 할당 후 print함수 호출
// -slicing problem defeated (dynamic)
// 클래스1을 가리키는 포인터변수를 선언, 클래스3으로 동적할당, print함수 호출, 동적할당 해제
// -slicing problem defeated (smart pointer)
// 스마트포인터로도 테스트

// std::vector로도 테스트
// 클래스1 객체형 std::vector를 선언하고 첫번째에는 클래스1형, 두번째에는 클래스3형을 넣어준 후 각각 print함수 호출
// 포인터변수, 동적할당, 스마트포인터

#include "date.h"
#include <memory>
#include <vector>

int main()
{
    // 5. main.cpp: 테스트파일
    // -try구문안에 객체를 입력받고, 출력하는 테스트를 해보기 
    // -catch구문에서는 예외클래스를 잡습니다. 
    // cerr을 이용해 메시지를 콘솔창으로 출력합니다. 

        using namespace JungYunchae2649114;

    try {
        date dat{-2000, 1, 100}; dat.print();
        dayOfYear day{dat}; day.print();
        std::cout << std::endl;
        
        date *pdat{&dat}; pdat->print();
        dayOfYear *pday{pdat}; pday->print();
        std::cout << std::endl;

        dayOfYear* pd{ new date{2000, 2, 2}}; pd->print();
        std::cout << std::endl;

        std::unique_ptr<dayOfYear> uday{std::make_unique<date>(2000, 3, 3)}; uday->print();
        //auto udat{std::make_unique<date>(&dat)}; udat->print();
        //auto uday{std::unique_ptr<dayOfYear>(udat)}; uday->print();
        std::cout << std::endl;

        std::vector<dayOfYear> vday; vday.push_back(day); vday.push_back(dat);
        //std::vector<dayOfYear> vday{day, dat};
        for(const auto& vi: vday)
            vi.print();
        std::cout <<std::endl;

        std::vector<dayOfYear*> vp; 
        vp.push_back(pday); vp.push_back(pdat); vp.push_back(pd);
        for (const auto& vi: vp)
            vi->print();
        std::cout << std::endl;

        std::vector<std::unique_ptr<dayOfYear>> vu;
        //vu.push_back(uday); (불가) -> unique라서 shared는 ㄱㅊ
        vu.push_back(std::move(uday)); 
        vu.push_back(std::make_unique<dayOfYear>(4, 4));
        for (const auto& vi : vu)
            vi->print();

        delete pd;

    }  

    catch(const myException& e) //객체를 활용해야 한다면 객체 이름도 쓰기
    {
        std::cerr << e.getMessage();
    }
    
    return 0;
}