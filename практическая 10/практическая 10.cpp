// практическая 10.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

using namespace std;
#include <iostream>
#include <locale>
#include <conio.h>
#include <windows.h>

DWORD hThreadID1, hThreadID2, hThreadID3, hThreadID4;
HANDLE hThread4 = nullptr;

volatile long long iteration1 = 0;
volatile long long iteration2 = 0;
volatile long long iteration3 = 0;
volatile long long iteration4 = 0;

DWORD WINAPI ThreadIncrement(LPVOID lpParam) {
    while (true) {
        volatile double x = 0;
        for (int i = 0; i < 1000; ++i) {
            x += sin(i) * sqrt(i);
        }
        iteration1++;
    }
    return 0;

   /* long long incr = 0;

    while (true) 
    {
        incr++;

        iteration1++;
    }
    return 0;*/
}

DWORD WINAPI ThreadFibonacci(LPVOID lpParam) {
    while (true) {
        volatile double x = 0;
        for (int i = 0; i < 1000; ++i) {
            x += sin(i) * sqrt(i);
        }
        iteration2++;
    }
    return 0;

   /* long long a = 0;
    long long b = 1;

    while (true) 
    {
        long long c = a + b;
        a = b;
        b = c;

        iteration2++;
    }
    return 0;*/
}

DWORD WINAPI ThreadFactorial(LPVOID lpParam) {
    while (true) {
        volatile double x = 0;
        for (int i = 0; i < 1000; ++i) {
            x += sin(i) * sqrt(i);
        }
        iteration3++;
    }
    return 0;

    /*long long num = 1;
    long long factrl = 1;

    while (true) 
    {
        factrl *= num;
        num++;

        iteration3++;
    }к4
    return 0;*/
}

DWORD WINAPI Loader(LPVOID lpParam) {
    while (true) {
        volatile double x = 0;
        for (int i = 0; i < 1000; ++i) {
            x += sin(i) * sqrt(i);
        }
        iteration4++;
    }
    return 0;
}

int main()
{
    setlocale(0, "RUS");

    const char* status1 = "LOWEST";
    const char* status2 = "BELOW_NORMAL";
    const char* status3 = "NORMAL";
    const char* status4 = "HIGHEST";

    bool flagZapusk = false;
    bool flagDown = false;

    cout << "-----------МЕНЮ-----------" << "\n";
    cout << "0 - Запустить поток-нагрузчик" << "\n";
    cout << "1 - сменить приоритет потока 1 на -> низкий " << "\n";
    cout << "2 - сменить приоритет потока 1 на -> ниже нормального" << "\n";
    cout << "3 - сменить приоритет потока 1 на -> нормальный" << "\n";
    cout << "\n";

    cout << "4 - сменить приоритет потока 2 на -> низкий " << "\n";
    cout << "5 - сменить приоритет потока 2 на -> ниже нормального" << "\n";
    cout << "6 - сменить приоритет потока 2 на -> нормальный" << "\n";
    cout << "\n";

    cout << "7 - сменить приоритет потока 3 на -> низкий " << "\n";
    cout << "8 - сменить приоритет потока 3 на -> ниже нормального" << "\n";
    cout << "9 - сменить приоритет потока 3 на -> нормальный" << "\n";
    cout << "\n";
    cout << "z - сменить приоритет потока-нагрузчика на -> нормальный" << "\n";

    cout << "\n";

    HANDLE hThread1 = CreateThread(NULL, 0, ThreadIncrement, NULL, 0, &hThreadID1);
    HANDLE hThread2 = CreateThread(NULL, 0, ThreadFibonacci, NULL, 0, &hThreadID2);
    HANDLE hThread3 = CreateThread(NULL, 0, ThreadFactorial, NULL, 0, &hThreadID3);

    if (hThread1 == NULL || hThread2 == NULL || hThread3 == NULL) {
        cout << "Ошибка создания потока(ов)" << endl;
        _getch();
        return 1;
    }

    //ниже норм
    if (!SetThreadPriority(hThread1, THREAD_PRIORITY_LOWEST)) {
        cout << "Не удалось установить приоритет потоку 1";
        return GetLastError();
    }

    //норм
    if (!SetThreadPriority(hThread2, THREAD_PRIORITY_BELOW_NORMAL)) {
        cout << "Не удалось установить приоритет потоку 2";
        return GetLastError();
    }

    //выше норм
    if (!SetThreadPriority(hThread3, THREAD_PRIORITY_NORMAL)) {
        cout << "Не удалось установить приоритет потоку 3";
        return GetLastError();
    }

    SetThreadAffinityMask(hThread1, 1);
    SetThreadAffinityMask(hThread2, 1);
    SetThreadAffinityMask(hThread3, 1);

    while (true) {
        Sleep(1000);

        int i1 = iteration1;
        iteration1 = 0;
        int i2 = iteration2;
        iteration2 = 0;
        int i3 = iteration3;
        iteration3 = 0;
        int i4 = iteration4;
        iteration4 = 0;

        //if (i4 > i1 && i4 > i2 && i4 > i3) {
        //    //тепрь средн
        //    if (!flagDown) {
        //        if (!SetThreadPriority(hThread4, THREAD_PRIORITY_NORMAL)) {
        //            cout << "Не удалось установить приоритет потоку-нагрузчику";
        //            return GetLastError();
        //        }

        //        status4 = "NORMAL";

        //        flagDown = true;
        //    }
        //}

        if (flagZapusk) {
            cout << "Поток Нагрузчик " << "-> " << i4 << " итер/сек (приоритет: " << status4 << " )" << "\n";
        }

        cout << "Поток 1 -> ID: " << hThreadID1 << " -> " << i1 << " итер/сек (приоритет: " << status1 << " )" << "\n";
        cout << "Поток 2 -> ID: " << hThreadID2 << " -> " << i2 << " итер/сек (приоритет: " << status2 << " )" << "\n";
        cout << "Поток 3 -> ID: " <<  hThreadID3 << " -> " << i3 << " итер/сек (приоритет: " << status3 << " )" << "\n";

        cout << "\n";

        if (_kbhit()) 
        {
            char click = _getch();
            switch (click) {
                case '0': {
                    if (!flagZapusk) {
                        hThread4 = CreateThread(NULL, 0, Loader, NULL, 0, &hThreadID4);

                        if (hThread4 == NULL) {
                            cout << "Ошибка создания потока нагрузчика" << endl;
                            _getch();
                            return 1;
                        }

                        //пока чт высок
                        if (!SetThreadPriority(hThread4, THREAD_PRIORITY_HIGHEST)) {
                            cout << "Не удалось установить приоритет потоку-нагрузчику";
                            return GetLastError();
                        }

                        SetThreadAffinityMask(hThread4, 1);

                        status4 = "HIGHEST";
                        flagZapusk = true;
                    }
                    break;
                }

                case 'z': {
                    if (!SetThreadPriority(hThread4, THREAD_PRIORITY_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку-нагрузчику";
                        return GetLastError();
                    }

                    status4 = "NORMAL";
                    cout << "Изменен приоритет потока-нагрузчика на -> NORMAL" << "\n";
                    break;
                }

                case '1': {
                    if (!SetThreadPriority(hThread1, THREAD_PRIORITY_LOWEST)) {
                        cout << "Не удалось установить приоритет потоку 1";
                        return GetLastError();
                    }

                    status1 = "LOWEST";
                    cout << "Изменен приоритет потока 1 на -> LOWEST" << "\n";
                    break;
                }

                case '2': {
                    if (!SetThreadPriority(hThread1, THREAD_PRIORITY_BELOW_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 1";
                        return GetLastError();
                    }

                    status1 = "BELOW_NORMAL";
                    cout << "Изменен приоритет потока 1 на -> BELOW_NORMAL" << "\n";
                    break;
                }

                case '3': {
                    if (!SetThreadPriority(hThread1, THREAD_PRIORITY_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 1";
                        return GetLastError();
                    }

                    status1 = "NORMAL";
                    cout << "Изменен приоритет потока 1 на -> NORMAL" << "\n";
                    break;
                }

                case '4': {
                    if (!SetThreadPriority(hThread2, THREAD_PRIORITY_LOWEST)) {
                        cout << "Не удалось установить приоритет потоку 2";
                        return GetLastError();
                    }

                    status2 = "LOWEST";
                    cout << "Изменен приоритет потока 2 на -> LOWEST" << "\n";
                    break;
                }

                case '5': {
                    if (!SetThreadPriority(hThread2, THREAD_PRIORITY_BELOW_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 2";
                        return GetLastError();
                    }

                    status2 = "BELOW_NORMAL";
                    cout << "Изменен приоритет потока 2 на -> BELOW_NORMAL" << "\n";
                    break;
                }

                case '6': {
                    if (!SetThreadPriority(hThread2, THREAD_PRIORITY_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 2";
                        return GetLastError();
                    }

                    status2 = "NORMAL";
                    cout << "Изменен приоритет потока 2 на -> NORMAL" << "\n";
                    break;
                }

                case '7': {
                    if (!SetThreadPriority(hThread3, THREAD_PRIORITY_LOWEST)) {
                        cout << "Не удалось установить приоритет потоку 3";
                        return GetLastError();
                    }

                    status3 = "LOWEST";
                    cout << "Изменен приоритет потока 3 на -> LOWEST" << "\n";
                    break;
                }

                case '8': {
                    if (!SetThreadPriority(hThread3, THREAD_PRIORITY_BELOW_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 3";
                        return GetLastError();
                    }

                    status3 = "BELOW_NORMAL";
                    cout << "Изменен приоритет потока 3 на -> BELOW_NORMAL" << "\n";
                    break;
                }

                case '9': {
                    if (!SetThreadPriority(hThread3, THREAD_PRIORITY_NORMAL)) {
                        cout << "Не удалось установить приоритет потоку 3";
                        return GetLastError();
                    }

                    status3 = "NORMAL";
                    cout << "Изменен приоритет потока 3 на -> NORMAL" << "\n";
                    break;
                }
            }
        }
    }

    WaitForSingleObject(hThread1, INFINITE);
    WaitForSingleObject(hThread2, INFINITE);
    WaitForSingleObject(hThread3, INFINITE);

    CloseHandle(hThread1);
    CloseHandle(hThread2);
    CloseHandle(hThread3);

    return 0;
 }
