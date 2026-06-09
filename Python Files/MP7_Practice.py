class List:
    def __init__(self, name = "", age = 0):
        self.name = name
        self.age = age

class Stack:
    def __init__(self):
        pass
class ADTStack:
    def __init__(self):
        self.Stack = []
        self.Max = 15

    def isfull(self):
        return len(self.Stack) >= self.Max
    def isempty(self):
        return len(self.Stack) == 0

    def makenull(self):
        self.Stack = []

    def push(self, List):
        if self.isfull():
            print ("The Stack is Full")
            return

        self.Stack.append(List)

    def pop(self):
        if self.isempty():
            print ("There is nothing to pop")
            return

        self.Stack.pop()

    def display(self):
      if len(self.Stack) == 0:
          print("The stack is empty")
          return
      print("The Stack contains:")
      for i in range(len(self.Stack) -1, -1 , -1):
          print(f"{self.Stack[i].name}, {self.Stack[i].age}")


def menu():
    print("1. Push")
    print("2. Pop")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    L = ADTStack()
    L.makenull()
    while True:
        choice = menu()
        if choice == 1:
            name = input("Enter your name: ")
            age = int(input("Enter your age: "))
            L.push(List(name, age))
        elif choice == 2:
            L.pop()
        elif choice == 3:
            L.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()
