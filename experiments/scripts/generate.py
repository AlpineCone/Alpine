"""Writes random scripts that use everything the test language has: generate.py <seed> <count>"""

import random
import sys

KINDS = ["int", "float", "bool", "string", "Vector2"]


class Script:
    def __init__(self, dice, name):
        self.dice = dice
        self.name = name
        self.fields = {"position": "Vector2"}
        self.functions = []  # name, result, parameters, cost
        self.events = {}
        self.lines = []
        self.used = 0

    def new_name(self, start):
        self.used += 1
        return f"{start}{self.used}"

    # ---------------------------------------------------------------- values

    def names(self, scope, kind):
        return [name for name, (form, _) in scope.items() if form == kind] + [n for n, form in self.fields.items() if form == kind]

    def constant(self, kind):
        d = self.dice
        if kind == "int":
            return str(d.choice([0, 1, 2, 3, 7, 10, 100, 2147483647]))
        if kind == "float":
            return d.choice(["0.0", "0.5", "1.25", "0.1", "3.0", "16.7", "100000.0", "2"])
        if kind == "bool":
            return d.choice(["true", "false"])
        if kind == "string":
            return d.choice(['"walk"', '"fire"', '"Ada"', '"a \\"b\\" {{c}}"', '""', '"grün\\n"'])
        return f"Vector2({self.constant('float')}, {self.constant('int')})"

    def value(self, scope, kind, depth, cost=1):
        """`cost` is how often this runs. Calls that would take too long are left out."""
        d = self.dice
        names = self.names(scope, kind)
        if depth <= 0:
            return d.choice(names) if names and d.random() < 0.7 else self.constant(kind)
        v = lambda k, less=1: self.value(scope, k, depth - less, cost)
        choices = [lambda: d.choice(names) if names else self.constant(kind)]
        lists = self.names(scope, f"List<{kind}>")
        if lists:
            choices.append(lambda: f"{d.choice(lists)}[{self.index(scope, depth, cost)}]")
        calls = [f for f in self.functions if f[1] == kind and f[3] * cost < 3000]
        if calls:
            choices += [lambda: self.call(scope, d.choice(calls), depth, cost)] * 2
        choices.append(lambda: f"(if ({v('bool')}) {v(kind)} else {v(kind)})")
        if kind == "int":
            choices += [lambda: f"({v('int')} {d.choice('+-*')} {v('int')})"] * 3
            choices += [lambda: f"({v('int')} {d.choice('/%')} {v('int')})", lambda: f"-{v('int', 2)}", lambda: f"int({v('float')})",
                        lambda: f"{d.choice(['min', 'max'])}({v('int')}, {v('int')})", lambda: f"clamp({v('int')}, 0, {v('int')})"]
            every = [n for k in KINDS for n in self.names(scope, f"List<{k}>")]
            if every:
                choices.append(lambda: f"{d.choice(every)}.length")
        elif kind == "float":
            mixed = lambda: v(d.choice(["float", "float", "int"]))
            choices += [lambda: f"({v('float')} {d.choice('+-*/')} {mixed()})", lambda: f"({mixed()} {d.choice('+-*/')} {v('float')})"] * 2
            choices += [lambda: f"-{v('float', 2)}", lambda: f"{d.choice(['abs', 'floor', 'sqrt', 'sin', 'cos'])}({mixed()})",
                        lambda: f"{d.choice(['min', 'max', 'random'])}({v('float')}, {mixed()})", lambda: "step", lambda: f"length({v('Vector2')})",
                        lambda: f"input.axis({v('string', 2)})"]
            vectors = self.names(scope, "Vector2")
            choices.append(lambda: f"{d.choice(vectors)}.{d.choice('xy')}")
        elif kind == "bool":
            same = d.choice(KINDS)
            number = d.choice(["int", "float"])
            choices += [lambda: f"({v(number)} {d.choice(['<', '<=', '>', '>=', '==', '!='])} {v(number)})"] * 3
            choices += [lambda: f"({v(same)} {d.choice(['==', '!='])} {v(same)})", lambda: f"!{v('bool', 2)}", lambda: f"input.pressed({v('string', 2)})"]
            choices += [lambda: f"({v('bool')} {d.choice(['&&', '||'])} {v('bool')})"] * 2
        elif kind == "string":
            choices += [lambda: self.text(scope, depth, cost)] * 3
        else:
            choices += [lambda: f"({v('Vector2')} {d.choice('+-')} {v('Vector2')})", lambda: f"({v('Vector2')} * {v('float')})",
                        lambda: f"Vector2({v('float')}, {v('int')})", lambda: f"-{v('Vector2', 2)}"]
        return d.choice(choices)()

    def index(self, scope, depth, cost):
        """Mostly small, so that not every script ends with a mistake at once."""
        d = self.dice
        return d.choice(["0", "0", "1", f"abs{self.used}" if False else "0", self.value(scope, "int", depth - 2, cost)])

    def text(self, scope, depth, cost, kinds=KINDS):
        parts = []
        for _ in range(self.dice.randint(1, 3)):
            inner = self.value(scope, self.dice.choice(kinds), depth - 1, cost)
            parts.append(self.dice.choice(["", "x", " = ", "{{"]) + "{" + inner + "}")
        return '"' + "".join(parts) + '"'

    def call(self, scope, function, depth, cost):
        return f"{function[0]}({', '.join(self.value(scope, k, depth - 1, cost) for k in function[2])})"

    def kept_text(self, scope):
        """A text that does not contain others, because those would grow without an end."""
        kinds = ["int", "float", "bool", "Vector2"]
        plain = {n: f for n, f in scope.items() if f[0] in kinds}
        if self.dice.random() < 0.3:
            return self.constant("string")
        saved, self.functions = self.functions, []
        result = self.text(plain, 1, 1, kinds)
        self.functions = saved
        return result

    # ------------------------------------------------------------ statements

    def write(self, depth, text):
        self.lines.append("    " * depth + text)

    def block(self, scope, depth, cost, waits, result, loops=0):
        inner = dict(scope)
        self.write(depth, "{")
        for _ in range(self.dice.randint(1, 4)):
            self.statement(inner, depth + 1, cost, waits, result, loops)
        self.write(depth, "}")

    def statement(self, scope, depth, cost, waits, result, loops):
        d = self.dice
        kind = d.choice(KINDS)
        value = lambda k, deep=3: self.value(scope, k, deep, cost)
        what = d.choice(["declare", "declare", "assign", "assign", "assign", "if", "for", "while", "print", "list", "call", "send", "wait", "wait", "each", "end"])
        if what == "wait" and waits:
            if d.random() < 0.7:
                self.write(depth, f"wait {d.choice(['0.1', '0.3', '0', value('float', 1)])};")
            else:
                self.write(depth, f"wait until {value('bool')};")
        elif what == "declare":
            name = self.new_name("v")
            form = kind if d.random() < 0.8 else f"List<{kind}>"
            if form != kind:
                items = ", ".join(value(kind, 1) if kind != "string" else self.kept_text(scope) for _ in range(d.randint(0, 3)))
                self.write(depth, f"{form} {name} = [{items}];")
            else:
                word = d.choice(["val", "var", kind])
                self.write(depth, f"{word} {name} = {value(kind)};")
                if word == "val":
                    # An int stays one where a float would be possible.
                    pass
            can_change = form != kind or word != "val"
            scope[name] = (form if form != kind or word == kind else self.kind_of(kind, scope), can_change)
        elif what == "assign":
            self.assign(scope, depth, kind, value)
        elif what == "if":
            self.write(depth, f"if ({value('bool')})")
            self.block(scope, depth, cost, waits, result, loops)
            if d.random() < 0.5:
                self.write(depth, "else")
                self.block(scope, depth, cost, waits, result, loops)
        elif what == "for" and cost < 60:
            name = self.new_name("i")
            self.write(depth, f"for ({name} in {d.randint(-1, 2)}..{d.choice(['2', '4', 'clamp(' + value('int', 1) + ', 0, 4)'])})")
            self.block({**scope, name: ("int", False)}, depth, cost * 5, waits, result, loops + 1)
        elif what == "while" and cost < 60:
            name = self.new_name("n")
            self.write(depth, f"int {name} = 0;")
            self.write(depth, f"while ({name} < 3 && {value('bool', 2)})")
            self.write(depth, "{")
            self.write(depth + 1, f"{name} += 1;")
            inner = {**scope, name: ("int", False)}
            for _ in range(d.randint(1, 3)):
                self.statement(inner, depth + 1, cost * 3, waits, result, loops + 1)
            self.write(depth, "}")
        elif what == "each" and cost < 30:
            lists = self.names(scope, f"List<{kind}>")
            if lists:
                # The list must not grow inside, so its name is not known there.
                chosen = d.choice(lists)
                copy = self.new_name("l")
                self.write(depth, f"List<{kind}> {copy} = {chosen};")
                self.write(depth, f"while ({copy}.length > 4)")
                self.write(depth, "{")
                self.write(depth + 1, f"{copy}.removeAt({copy}.length / 2);")
                self.write(depth, "}")
                i, each = self.new_name("i"), self.new_name("e")
                self.write(depth, f"for ({i}, {each} in {copy})")
                self.write(depth, "{")
                if d.random() < 0.3:
                    self.write(depth + 1, f"if ({copy}.length > 1)")
                    self.write(depth + 1, "{")
                    self.write(depth + 2, f"{copy}.removeAt(0);")
                    self.write(depth + 1, "}")
                inner = {**scope, i: ("int", False), each: (kind, False)}
                for _ in range(d.randint(1, 3)):
                    self.statement(inner, depth + 1, cost * 4, waits, result, loops + 1)
                self.write(depth, "}")
        elif what == "list":
            lists = self.names(scope, f"List<{kind}>")
            if lists:
                chosen = d.choice(lists)
                action = d.random()
                item = value(kind) if kind != "string" else self.kept_text(scope)
                if action < 0.5:
                    self.write(depth, f"{chosen}.add({item});")
                elif action < 0.7:
                    self.write(depth, f"if ({chosen}.length > 0)")
                    self.write(depth, "{")
                    self.write(depth + 1, f"{chosen}.removeAt({d.choice(['0', chosen + '.length - 1', value('int', 1)])});")
                    self.write(depth, "}")
                elif action < 0.9:
                    sign = d.choice(["=", "+=", "-=", "*="]) if kind in ("int", "float") else "="
                    self.write(depth, f"{chosen}[{self.index(scope, 3, cost)}] {sign} {item};")
                elif kind == "Vector2":
                    self.write(depth, f"{chosen}[0].{d.choice('xy')} += {value('float')};")
                else:
                    other = d.choice(lists)
                    self.write(depth, f"{chosen} = {other};")
        elif what == "call":
            calls = [f for f in self.functions if f[1] == "void" and f[3] * cost < 3000]
            if calls:
                self.write(depth, self.call(scope, d.choice(calls), 3, cost) + ";")
        elif what == "send" and self.events and cost < 5 and result is None:
            name = d.choice(list(self.events))
            if d.random() < 0.3:
                self.write(depth, f"{name}({', '.join(value(k) if k != 'string' else self.kept_text(scope) for k in self.events[name])});")
        elif what == "end" and loops and d.random() < 0.5:
            self.write(depth, f"if ({value('bool', 1)})")
            self.write(depth, "{")
            self.write(depth + 1, d.choice(["break;", "continue;", "return;" if result in (None, "void") else f"return {self.value(scope, result, 1, cost)};"]))
            self.write(depth, "}")
        else:
            self.write(depth, f"print({self.text(scope, 3, cost)});")

    def kind_of(self, kind, scope):
        """What `val` makes of a value. Ints in a formula of floats are turned into floats."""
        text = self.lines[-1].split(" = ", 1)[1]
        if kind == "float" and text in ("2;",):
            return "int"
        if kind == "float" and (text.startswith("(if") or text.startswith("min") or text.startswith("max") or text.startswith("-2")):
            # Not worth finding out: nobody uses the name.
            return "unknown"
        return kind

    def assign(self, scope, depth, kind, value):
        d = self.dice
        places = [n for n, (form, can) in scope.items() if form == kind and can] + [n for n, form in self.fields.items() if form == kind]
        if not places:
            return self.write(depth, f"position.{d.choice('xy')} = {value('float')};")
        place = d.choice(places)
        if kind == "string":
            self.write(depth, f"{place} = {self.kept_text(scope)};")
        elif kind == "Vector2":
            action = d.random()
            if action < 0.4:
                self.write(depth, f"{place}.{d.choice('xy')} {d.choice(['=', '+=', '-=', '*=', '/='])} {value('float')};")
            elif action < 0.6:
                self.write(depth, f"{place} *= {value('float')};")
            else:
                self.write(depth, f"{place} {d.choice(['=', '+=', '-='])} {value('Vector2')};")
        else:
            sign = d.choice(["=", "=", "+=", "-=", "*=", "/="]) if kind != "bool" else "="
            self.write(depth, f"{place} {sign} {value(kind)};")

    # ---------------------------------------------------------- declarations

    def whole(self):
        d = self.dice
        self.write(0, f"object {self.name}")
        self.write(0, "{")
        for _ in range(d.randint(3, 8)):
            kind = d.choice(KINDS)
            name = self.new_name("f")
            if d.random() < 0.35:
                self.fields[name] = f"List<{kind}>"
                self.write(1, f"List<{kind}> {name} = [{', '.join(self.constant(kind) for _ in range(d.randint(0, 3)))}];")
            else:
                self.fields[name] = kind
                self.write(1, f"{kind} {name} = {self.constant(kind)};")
        for _ in range(d.randint(1, 3)):
            name = self.new_name("event")
            self.events[name] = [d.choice(KINDS) for _ in range(d.randint(0, 3))]
            self.write(1, f"event {name}({', '.join(f'{k} a{i}' for i, k in enumerate(self.events[name]))});")
        for _ in range(d.randint(2, 5)):
            self.function()
        self.write(1, "on start")
        self.block({}, 1, 1, True, None)
        self.write(1, "on update")
        self.block({}, 1, 1, d.random() < 0.3, None)
        for name, kinds in self.events.items():
            scope = {f"p{i}": (k, False) for i, k in enumerate(kinds)}
            self.write(1, f"on {name}({', '.join(f'{k} p{i}' for i, k in enumerate(kinds))}){d.choice(['', ' restart'])}")
            self.block(scope, 1, 1, d.random() < 0.6, None)
        self.write(0, "}")
        return "\n".join(self.lines)

    def function(self):
        d = self.dice
        name = self.new_name("g")
        kinds = [d.choice(KINDS) for _ in range(d.randint(0, 3))]
        result = d.choice(KINDS + ["void"])
        scope = {f"p{i}": (k, False) for i, k in enumerate(kinds)}
        self.write(1, f"{result} {name}({', '.join(f'{k} p{i}' for i, k in enumerate(kinds))})")
        self.write(1, "{")
        before = len(self.lines)
        for _ in range(d.randint(1, 4)):
            self.statement(scope, 2, 4, False, result, 0)
        if result != "void":
            # Some call themselves, with or without an end.
            if d.random() < 0.15:
                own = (name, result, kinds, 0)
                self.write(2, f"if ({self.value(scope, 'bool', 2, 100)})")
                self.write(2, "{")
                self.write(3, f"return {self.call(scope, own, 1, 100)};")
                self.write(2, "}")
            self.write(2, f"return {self.value(scope, result, 3, 4)};")
        self.write(1, "}")
        self.functions.append((name, result, kinds, 200 * (1 + len(self.lines) - before) // 10))


def main():
    seed, count = int(sys.argv[1]), int(sys.argv[2])
    dice = random.Random(seed)
    print("\n\n".join(Script(dice, f"Random{i}").whole() for i in range(count)))


main()
