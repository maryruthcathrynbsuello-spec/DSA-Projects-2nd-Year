import os.path
import os
from difflib import Match
def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

class Node:
    def __init__(self, name, age):
        self.name = name
        self.age = age
        self.next = None

class LinkedList:
    def __init__(self):
        self.head = None
        self.load_from_file()

    def add(self, name, age):
        p = q = self.head
        newNode = Node(name, age)

        while (p is not None):
            q = p
            p = p.next

        if p == self.head:
            self.head = newNode
        else:
            q.next = newNode

        newNode.next = p
        self.save_to_file()

    def remove(self, name, age):
        p = q = self.head
        while p is not None and p.name !=name:
            q = p
            p = p.next
        if p is None:
            print("Not Found")

        else:
            if p == self.head:
                self.head = p.next
            else:
                q.next = p.next
            del p
            self.save_to_file()

    def display(self):
        p = self.head
        print ("The list contains")
        print("Name   Age     Remarks")
        while p is not None:
            remarks = "minor" if p.age < 18 else "adult"
            print(p.name, p.age, remarks)
            p = p.next

    def save_to_file(self):
        try:
            file = open("MP17Records.txt", "w")
            p = self.head

            while p is not None:
                file.write(f"{p.name}, {p.age}\n")
                p = p.next

            file.close()
        except FileNotFoundError:
            print("File not found")


    def load_from_file(self):
        try:
            file = open("MP17Records.txt", "r")
            for line in file:
                line = line.strip().split(",")
                name = line[0]
                age = line[1]
                self.add(name, int(age))
            file.close()
        except FileNotFoundError:
            print("File not found")

def menu():
    print("Menu")
    print("1. Add")
    print("2. Delete")
    print("3. Display")
    print("4. Exit")
    menu = int(input("Enter your choice: "))
    return menu

def main():
    l = LinkedList()
    while True:
        clear_screen()
        match menu():
            case 1:
                name = input("Enter your name: ")
                age = int(input("Enter your age: "))
                l.add(name, age)
            case 2:
                name = input("Enter your name: ")
                l.remove(name)
            case 3:
                clear_screen()
                l.display()
            case 4:
                exit(0)
            case _:

                print("Invalid Choice")


main()
