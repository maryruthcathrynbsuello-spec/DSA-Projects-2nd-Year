class Record:
    def __init__(self, x):
        self.data = x

class Node:
    def __init__(self, data):
        self.data = data
        self.next = None

class SinglyLinkedList:
    def __init__(self):
        self.head = None

    def makenull(self):
        self.head = None

    def push(self, x):
        newNode = Node(x)
        if self.head is None:
            self.head = newNode
            return
        p = self.head
        while p.next is not None:
            p = p.next
        p.next = newNode

    def display(self):
        p = self.head

        while p is not None:
            print(p.data, end = " ")
            p = p.next
        print()

    def merge(self, other):
        if self.head is None:
            return
        if other.head is None:
            other.head = self.head
            return
        p = other.head

        while p.next is not None:
            p = p.next
        p.next = self.head

def menu():
    print("1.Add for list 1")
    print("2.Add list 2")
    print("3.Merge lists ")
    print("4.Display list 1")
    print("5. Display list 2")
    print("6. Display Merge lists")
    print("7.Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    S1 = SinglyLinkedList()
    S2 = SinglyLinkedList()
    S1.makenull()
    S2.makenull()

    while True:
        choice = menu()
        if choice == 1:
            l1 = input("Enter list 1: ")
            S1.push(l1)
        elif choice == 2:
            l2 = input("Enter list 2: ")
            S2.push(l2)
        elif choice == 3:
            S1.merge(S2)
            print("List merged successfully")
        elif choice == 4:
            S1.display()
        elif choice == 5:
            S2.display()
        elif choice == 6:
            print("Merged Lists:", end =" ")
            merged_list = SinglyLinkedList()
            p = S1.head
            while p is not None:
                merged_list.push(p.data)
                p = p.next

            p = S2.head
            while p is not None:
                merged_list.push(p.data)
                p = p.next
            merged_list.display()
        elif choice == 7:
            exit()
        else:
            print("Invalid choice")


main()

