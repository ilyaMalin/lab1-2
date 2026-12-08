import numpy as np
from sklearn.linear_model import LinearRegression

n = int(input("Количество точек?: "))

print("\nОДИНОЧНАЯ ЛИНЕЙНАЯ РЕГРЕССИЯ")

budgets = []
sales1 = []
for i in range(n):
    print(f"\nТочка {i+1}:")
    b = float(input("Бюджет: "))
    s = float(input("Продажи: "))
    budgets.append(b)
    sales1.append(s)

X1 = np.array(budgets).reshape(-1, 1)
y1 = np.array(sales1)

model1 = LinearRegression()
model1.fit(X1, y1)

print(f"Уравнение: Sales = {model1.intercept_:.2f} + {model1.coef_[0]:.3f} * Budget")

print("\nСравнение с исходными данными:")
for i in range(n):
    pred = model1.intercept_ + model1.coef_[0] * budgets[i]
    print(f"Точка {i+1}:\n Бюджет: {budgets[i]} Реальные продажи: {sales1[i]:.2f}, Предсказание:{pred:.2f}")

print("\nМНОЖЕСТВЕННАЯ ЛИНЕЙНАЯ РЕГРЕССИЯ")

internet = []
tv = []
print_ad = []
sales2 = []
for i in range(n):
    print(f"\nТочка {i+1}:")
    i_net = float(input("Бюджет на интернет: "))
    i_tv = float(input("Бюджет на ТВ: "))
    i_print = float(input("Бюджет на печать: "))
    s = float(input("Продажи: "))
    internet.append(i_net)
    tv.append(i_tv)
    print_ad.append(i_print)
    sales2.append(s)

X2 = np.column_stack((internet, tv, print_ad))
y2 = np.array(sales2)

model2 = LinearRegression()
model2.fit(X2, y2)

print(f"\nУравнение: Sales = {model2.intercept_:.2f} + {model2.coef_[0]:.3f} * Internet + {model2.coef_[1]:.3f} * TV + {model2.coef_[2]:.3f} * Print")

print("\nСравнение с исходными данными:")
for i in range(n):
    pred = (model2.intercept_ + model2.coef_[0] * internet[i] + model2.coef_[1] * tv[i] + model2.coef_[2] * print_ad[i])
    print(f"Точка {i+1}:")
    print(f"  Internet : {internet[i]}\t TV: {tv[i]}\t Print: {print_ad[i]} \tРеальные продажи: {sales2[i]:.2f}\t Предсказание: {pred:.2f}")