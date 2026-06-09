class Node:
    def __init__(self, data):
        self.data = data
        self.prev = None

class ADTList:
    def __init__(self):
        self.top = None

    def makenull(self):
        self.top = None

    def push(self, data):
        newNode = Node(data)
        if self.top == None:
            self.top = newNode
        else:
            newNode.prev = self.top
            self.top = newNode
        print("Successfully pushed")

    def pop(self):
        if self.top == None:
            print("There is nothing to pop")
            return

        p = self.top
        self.top = self.top.prev
        del p
        print("Successfully popped")

    def display(self):
        if self.top == None:
            print("There is nothing to display")
            return
        p = self.top
        i = 1
        while p is not None:
            print(f"{i}.) {p.data}")
            p = p.prev
            i += 1


def menu():
    print("1. Push")
    print("2. Pop")
    print("3.Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    S = ADTList()
    S.makenull()

    while True:
        choice = menu()
        if choice == 1:
            data = int(input("Enter your data: "))
            S.push(data)
        elif choice == 2:
            S.pop()
        elif choice == 3:
            S.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()