from experta import Fact, KnowledgeEngine, Rule, MATCH, Field

class BracketString(Fact):
    value = Field(str)

class Correct(Fact):
    result = Field(bool)

class BracketChecker(KnowledgeEngine):
    @Rule(BracketString(value=MATCH.s))
    def check(self, s):
        stack = []
        pairs = {')': '(', ']': '[', '}': '{', '>': '<'}
        for ch in s:
            if ch in '([{<':
                stack.append(ch)
            elif ch in ')]}>':
                if not stack or stack[-1] != pairs[ch]:
                    self.declare(Correct(result=False))
                    return
                stack.pop()
        self.declare(Correct(result=not bool(stack)))

    @Rule(Correct(result=True))
    def success(self):
        print("Правильно расставлены скобки")

    @Rule(Correct(result=False))
    def fail(self):
        print("Ошибка в расставлении скобок")

if __name__ == "__main__":
    string = input("Введите строку из скобок: ")
    engine = BracketChecker()
    engine.reset()
    engine.declare(BracketString(value=string))
    engine.run()