#include <iostream>
#include <windows.h>
int money = 1000;

CRITICAL_SECTION cs;
int count = 0;
DWORD WINAPI Up() {
    
    int countUp = 0;
    
    while (countUp < 50) {
        
        if (countUp > 50) {
            break;
        }
        else {
            EnterCriticalSection(&cs);
            countUp++;
            money += 100;
            count++;
            std::cout << "Операция пополнения, баланс:" << money << " Кол-во операций: " << count << std::endl;
            LeaveCriticalSection(&cs);
        }
        Sleep(5);
    }
    return 0;
}
DWORD WINAPI Down() {
    int countDown = 0;  
    
    while (countDown < 50) {
        
        if (countDown > 50) {
            break;
        }
        else {
            EnterCriticalSection(&cs);
            countDown++;
            money -= 100;
            count++;
            std::cout << "Операция снятия, баланс:" << money << " Кол-во операций: " << count << std::endl;
            LeaveCriticalSection(&cs);
            
            
        }
        Sleep(10);
    }
    return 0;
}



int main()
{
    setlocale(LC_ALL,"ru");
    InitializeCriticalSection(&cs);
    DWORD IdThreadUp;
    HANDLE hThreadUp = CreateThread(NULL,NULL,(LPTHREAD_START_ROUTINE)Up,NULL,NULL,&IdThreadUp);
    if (hThreadUp == NULL) {
        std::cout << "Проблема создания потока" << std::endl;
        return GetLastError();
    }
    DWORD IdThreadDown;
    HANDLE hThreadDown = CreateThread(NULL,NULL,(LPTHREAD_START_ROUTINE)Down,NULL,NULL,&IdThreadDown);
    if (hThreadDown == NULL) {
        std::cout << "Проблема создания потока" << std::endl;
        return GetLastError();
    }
    WaitForSingleObject(hThreadUp,INFINITE);
    WaitForSingleObject(hThreadDown,INFINITE);
    DeleteCriticalSection(&cs);
    CloseHandle(hThreadUp);
    CloseHandle(hThreadDown);
}
