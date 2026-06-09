import json

class Node:
    def __init__(self, name = "", age = 0):
        self.name = name
        self.age = age
        self.next = None
        self.prev = None

class DoublyLinkedList:
    def __init__(self):
        self.head = None
        self.tail = None

    def save_jason(self):
        data = []

        tail = self.head
        while tail is not None:
            data.append({"name": tail.name, "age": tail.age})
            tail = tail.next

        f = open("MP18jason.txt", "w")
        json.dump(data, f)
        f.close()

    def load_jason(self):
        try:
            f = open("MP18jason.txt", "r")
            data = json.load(f)
            f.close()

            self.head = None
            self.tail = None

            for rec in data:
                self.add(rec["name"], rec["age"])

        except FileNotFoundError:
            print("File not found")

    def add(self, name, age):
        newNode = Node(name, age)

        if self.head is None:
            self.head = newNode
            self.tail = newNode
            return

        self.tail.next = newNode
        newNode.prev = self.tail
        self.tail = newNode
        return


    def delete(self, name):
        if self.head is None:
            print("The LIst is Empty")
            return

        current = self.head

        while current is not None and current.name != name:
            current = current.next

        if current is None:
            print("Name not found")
            return

        #if nasa head iddelete
        if current == self.head:
            self.head = current.next

            if self.head is not None:
                self.head.prev = None
            else:
                self.tail = None
            print("Deleted SUccessfully")
            return

        #if nasa tail idedelete
        if current == self.tail:
            self.tail = current.prev

            if self.tail is not None:
                self.tail.next = None
            else:
                self.tail = None
            print("Deleted SUccessfully")
            return

        #if nasa gitna idedelete
        current.prev.next = current.next
        current.next.prev = current.prev
        print("Deleted Successfully")

    def display(self):
        if self.head is None:
            print("The List is empty")
            return
        tail = self.head
        i = 1
        while tail is not None:
            print(f"{i}.) {tail.name} {tail.age}")
            tail = tail.next
            i += 1

def menu():
    print("DOUBLY LINKED LIST")
    print("1. Add")
    print("2. Delete")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice


def main():
    D = DoublyLinkedList()
    D.load_jason()
    while True:
        choice = menu()
        if choice == 1:
            D.add(input("Enter your name: "), int(input("Enter your age: ")))
            D.save_jason()
        elif choice == 2:
            D.delete(input("Enter your name: "))
            D.save_jason()
        elif choice == 3:
            D.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid Choice")

main()

