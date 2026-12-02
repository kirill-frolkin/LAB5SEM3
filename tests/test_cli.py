from pathlib import Path
import subprocess
import sys

binary = Path(sys.argv[1] if len(sys.argv) > 1 else './lab5').resolve()
def run(*args, data=''):
    return subprocess.run([str(binary), *args], input=data, text=True,
                          capture_output=True, encoding='utf-8', check=True).stdout

demo = run('--demo')
for expected in ('405000.00', '225000.00', 'Иван Орлов', '140000.00'):
    assert expected in demo, expected

session = run(data='6\nBackend\nТестовый отдел\n5\nТестовый отдел\nПётр Петров\nИнженер\n-1\n1000\n200\n2\n4\n7\nBackend\nТестовый отдел\n2\n0\n')
for expected in ('Подразделение добавлено', 'Сотрудник добавлен', 'Введите неотрицательное',
                 '406200.00', 'Элемент удалён', '405000.00'):
    assert expected in session, expected
assert run(data='5\nНеизвестный отдел\n0\n').count('Подразделение не найдено') == 1
assert 'Введите номер пункта меню' in run(data='abc\n0\n')
print('Интерактивная проверка и демонстрация пройдены.')
