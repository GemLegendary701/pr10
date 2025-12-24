#include <iostream>
#include <conio.h>
#include <Windows.h>
volatile long countIterations = 0;
volatile long factorialIterations = 0;
volatile long fibonacciIterations = 0;
HANDLE countThread;
HANDLE factorialThread;
HANDLE fibonacciThread;
HANDLE loaderThread;
HANDLE printerThread;
DWORD WINAPI Increment(LPVOID param)
{
	while (true)
	{
		countIterations++;
	}
	return 0;
}
DWORD WINAPI Factorial(LPVOID param)
{
	int number = 5;
	int result = 1;
	while (true)
	{
		for (int i = 1; i <= number; i++)
		{
			result *= i;
		}
		result = 1;
		factorialIterations++;
	}
	return 0;
}
DWORD WINAPI Fibonacci(LPVOID param)
{
	int prev = 0;
	int next = 1;
	while (true)
	{
		int temp = prev + next;
		prev = next;
		next = temp;

		fibonacciIterations++;
	}
	return 0;
}
DWORD WINAPI Loader(LPVOID param)
{
	double result = 0.0;
	while (true)
	{
		for (int i = 0; i < 10000; i++)
		{
			result += sqrt((double)i) * sin((double)i);
		}
	}
	return 0;
}
DWORD WINAPI PrintInfo(LPVOID param)
{
	while (true)
	{
		system("cls");
		std::cout << "Поток инкремента:\n";
		std::cout << "   ID: " << GetThreadId(countThread);
		std::cout << "   Итераций: " << countIterations;
		std::cout << "   Приоритет: " << GetThreadPriority(countThread) << "\n\n";

		std::cout << "Поток факториала:\n";
		std::cout << "   ID: " << GetThreadId(factorialThread);
		std::cout << "   Итераций: " << factorialIterations;
		std::cout << "   Приоритет: " << GetThreadPriority(factorialThread) << "\n\n";

		std::cout << "Поток Фибоначчи:\n";
		std::cout << "   ID: " << GetThreadId(fibonacciThread);
		std::cout << "   Итераций: " << fibonacciIterations;
		std::cout << "   Приоритет: " << GetThreadPriority(fibonacciThread) << "\n\n";

		std::cout << "Нагрузчик:\n";
		std::cout << "   ID: " << GetThreadId(loaderThread);
		std::cout << "   Приоритет: " << GetThreadPriority(loaderThread) << "\n\n";

		std::cout << "Задать приоритет для потока 1 (инкремент):\n";
		std::cout << "  q - Высокий     w - Нормальный    e - Низкий\n\n";

		std::cout << "Задать приоритет для потока 2 (факториал):\n";
		std::cout << "  a - Высокий     s - Нормальный    d - Низкий\n\n";

		std::cout << "Задать приоритет для потока 3 (Фибоначчи):\n";
		std::cout << "  z - Высокий     x - Нормальный    c - Низкий\n\n";

		std::cout << "t - Запустить нагрузчик на 3 секунды\n";
		std::cout << "r - Сбросить все приоритеты к начальным\n";
		std::cout << "0 - Выход из программы\n";

		Sleep(1000);
	}
	return 0;
}

int main()
{
	setlocale(0, "rus");
	DWORD threadId;
	countThread = CreateThread(NULL, 0, Increment, NULL, 0, &threadId);
	SetThreadPriority(countThread, THREAD_PRIORITY_LOWEST);

	factorialThread = CreateThread(NULL, 0, Factorial, NULL, 0, &threadId);
	SetThreadPriority(factorialThread, THREAD_PRIORITY_BELOW_NORMAL);

	fibonacciThread = CreateThread(NULL, 0, Fibonacci, NULL, 0, &threadId);
	SetThreadPriority(fibonacciThread, THREAD_PRIORITY_ABOVE_NORMAL);

	loaderThread = CreateThread(NULL, 0, Loader, NULL, CREATE_SUSPENDED, &threadId);
	SetThreadPriority(loaderThread, THREAD_PRIORITY_NORMAL);

	printerThread = CreateThread(NULL, 0, PrintInfo, NULL, 0, &threadId);

	Sleep(3000);
	char choice;
	do
	{
		choice = _getch();
		switch (choice)
		{
		case 'q':
			SetThreadPriority(countThread, THREAD_PRIORITY_HIGHEST);
			break;
		case 'w':
			SetThreadPriority(countThread, THREAD_PRIORITY_NORMAL);
			break;
		case 'e':
			SetThreadPriority(countThread, THREAD_PRIORITY_LOWEST);
			break;
		case 'a':
			SetThreadPriority(factorialThread, THREAD_PRIORITY_HIGHEST);
			break;
		case 's':
			SetThreadPriority(factorialThread, THREAD_PRIORITY_NORMAL);
			break;
		case 'd':
			SetThreadPriority(factorialThread, THREAD_PRIORITY_LOWEST);
			break;
		case 'z':
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_HIGHEST);
			break;
		case 'x':
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_NORMAL);
			break;
		case 'c':
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_LOWEST);
			break;
		case 't':
		{
			SetThreadPriority(countThread, THREAD_PRIORITY_IDLE);
			SetThreadPriority(factorialThread, THREAD_PRIORITY_IDLE);
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_IDLE);
			Sleep(1000);
			SetThreadPriority(loaderThread, THREAD_PRIORITY_TIME_CRITICAL);
			ResumeThread(loaderThread);
			Sleep(5000);

			SetThreadPriority(loaderThread, THREAD_PRIORITY_NORMAL);
			Sleep(1000);
			SetThreadPriority(countThread, THREAD_PRIORITY_LOWEST);
			SetThreadPriority(factorialThread, THREAD_PRIORITY_BELOW_NORMAL);
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_ABOVE_NORMAL);
			Sleep(1000);
			break;
		}
		case 'r':
			SetThreadPriority(countThread, THREAD_PRIORITY_LOWEST);
			SetThreadPriority(factorialThread, THREAD_PRIORITY_BELOW_NORMAL);
			SetThreadPriority(fibonacciThread, THREAD_PRIORITY_ABOVE_NORMAL);
			SetThreadPriority(loaderThread, THREAD_PRIORITY_NORMAL);
			std::cout << "\nВсе приоритеты сброшены\n";
			break;
		}
		Sleep(500);

	} while (choice != '0');
	CloseHandle(countThread);
	CloseHandle(factorialThread);
	CloseHandle(fibonacciThread);
	CloseHandle(loaderThread);
	CloseHandle(printerThread);
	return 0;
}