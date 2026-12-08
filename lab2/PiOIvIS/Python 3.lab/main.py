from kanren import facts, Relation, var, run, conde, eq

inform = "Информатика"
engl = "Английский"
math = "Математика"
hist = "История"

discipline = Relation()
result_admission = Relation()
attendance = Relation()

facts(discipline,
      ('Иванов', inform),
      ('Петров', engl),
      ('Сидоров', math),
      ('Королёв', hist))

facts(result_admission,
      ('Иванов', 'Допуск'),
      ('Петров', 'Допуск'),
      ('Сидоров', 'НЕ Допуск'),
      ('Королёв', 'НЕ Допуск'))

facts(attendance,
      ('Иванов', inform, 'Красавчик отличник миллиардер'),
      ('Петров', engl, 'Простительно'),
      ('Сидоров', math, 'ОТЧИСЛЕН!!!'),
      ('Королёв', hist, 'ОТЧИСЛЕН!!!'))

stud = var()
disc = var()
att_var = var()

def allowed_student(s, d):
    att = var()
    return conde([
        discipline(s, d),
        result_admission(s, 'Допуск'),
        attendance(s, d, att),
        eq(att, 'Красавчик отличник миллиардер')
    ], [
        discipline(s, d),
        result_admission(s, 'Допуск'),
        attendance(s, d, att),
        eq(att, 'Простительно')
    ])

result = run(0, (stud, disc), allowed_student(stud, disc))

print("Студенты, допущенные к экзамену по своей дисциплине:")
for s, d in result:
    print(f"{s} - {d}")