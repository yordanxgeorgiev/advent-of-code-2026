_input = """
"""

lines = _input.split("\n")

for i, line in enumerate(lines):
    if "if" in line:
        lines[i] += " else acc"

acc = 2026
exec("\n".join(lines))
print(acc)