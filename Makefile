# Простой Makefile для сборки калькулятора

calculator: calculator.c
	gcc -o calculator calculator.c -Wall -lm

clean:
	rm -f calculator

test: calculator
	@echo "=== Тестируем тригонометрический калькулятор ==="
	./calculator -o arcsin 0.5
	./calculator -o arccos 0.5 -m radians
	./calculator -o arcsin 0

help:
	@echo "Доступные команды:"
	@echo "  make       - собрать программу"
	@echo "  make clean - удалить собранную программу"
	@echo "  make test  - протестировать программу"
