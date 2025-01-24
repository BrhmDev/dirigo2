# Syntax reference
## Standard Library
move(file: string, destination: string)

copy(file: string, destination: string)

remove(file: string, destination: string)

## Loops
```
set file = dir("/photos"); // list of file names
for (file in files) {
    doSomething(file);
}
```
```
set i = 0;
while (i < 100) {
    print(i);
    print("\n");
}
```
## Function definitions
Functions are easy to define, they contain their own variable scope and support recursion.
```
func doThing(a, b, c) {
    print(a);
    print(b);
}

func plus(a, b) {
    return a + b;
}
```

## Lists
```
set list = ["a", "b", "c"]; // declare list
set listOfLists = [[1, 2, 2 + 1], [4, getNumber()]]; // declare list of lists

print(list[1]); // prints b

list[1] = "c";
print(list); // prints ["a", "c", "c"];
```

## If-else block
```
if (a < b) {
    print(a); // print value of a
} else {
    print(b); // print value of b
}

if (a == b) {
    print("ab"); // print "ab"
}

```

## Expressions
Dirigo expressions are powerful, you can use all the common operators 
('a + b', 'a - b', 'a * b','a / b', 'a < b', 'a > b', 'a == b','a != b', '!a', '-a' 'a && a', 'a || a'). Expressions adhere to the right precedence (see [operator precedence](https://en.cppreference.com/w/cpp/language/operator_precedence)) and you can use function calls, immediate values, strings, list declarations etc. in them. 

## Variable assignment

```
foo = 5; // error not defined
```
```
set foo = 5; // ok
foo = 6; // ok
```


