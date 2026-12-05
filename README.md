# Об’єктно-орієнтоване програмування — лабораторні роботи 1–8

Виконав: ст. гр. КІ-25-1 Хрін Я.В. (варіант 7). Мова — C++17.

| ЛР | Тема | Файли |
|----|------|-------|
| 1 | Взаємодія з об’єктом графічного інтерфейсу на основі класу таймера (WinAPI, RadioButton) | `Timer.h`, `RadioButtonView.h/.cpp`, `main.cpp`, `config.txt` |
| 2 | Проектування та реалізація класу «Пилосос з регулятором потужності» | `VacuumCleaner.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |
| 3 | Створення конструкторів і деструктора; клас «Динамічний рядок» | `VacuumCleaner.h/.cpp`, `DynString.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |
| 4 | Перевантаження операторів (`=`, `++`, `--`, `<<`) | `VacuumCleaner.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |
| 5 | Реалізація успадкування: трикутник → рівнобічний (рівнобедрений) / прямокутний | `Triangle.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |
| 6 | Реалізація динамічного поліморфізму (віртуальні методи) | `Figure.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |
| 7 | Створення шаблона класу `DynString<TPos>` | `DynString.h`, `Tee.h`, `main.cpp`, `input.txt` |
| 8 | Реалізація перехоплення виключень | `DustOverflowException.h`, `VacuumCleaner.h/.cpp`, `Tee.h`, `main.cpp`, `input.txt` |

Кожна програма читає вхідні дані з файлу (`input.txt`, для ЛР1 — `config.txt`)
і виводить результат на екран та у файл (`output.txt`, для ЛР1 — `log.txt`).

## Збирання (g++ / MinGW)

```
cd ЛР1 && g++ -std=c++17 -municode -mwindows -o lab1.exe main.cpp RadioButtonView.cpp
cd ЛР2 && g++ -std=c++17 -o lab2.exe main.cpp VacuumCleaner.cpp
cd ЛР3 && g++ -std=c++17 -o lab3.exe main.cpp VacuumCleaner.cpp DynString.cpp
cd ЛР4 && g++ -std=c++17 -o lab4.exe main.cpp VacuumCleaner.cpp
cd ЛР5 && g++ -std=c++17 -o lab5.exe main.cpp Triangle.cpp
cd ЛР6 && g++ -std=c++17 -o lab6.exe main.cpp Figure.cpp
cd ЛР7 && g++ -std=c++17 -o lab7.exe main.cpp
cd ЛР8 && g++ -std=c++17 -o lab8.exe main.cpp VacuumCleaner.cpp
```

Програму запускати з її теки, щоб вона знайшла вхідний файл.
