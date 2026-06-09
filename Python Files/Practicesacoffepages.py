class Node:
    def __init__(self, name, age):
        self.name = name
        self.age = age
        self.next = None

class ADTList:
    def __init__(self):
        self.rear = None
        self.front = None

    def enqueue(self, name, age):
        newNode = Node(name, age)
        p = q = self.front
        while p is not None and p.age > age:
            q = p
            p = p.next

        if p == self.front:
            self.front = newNode
        else:
            q.next = newNode
        newNode.next = p
        print("Successfully Queued")


    def dequeue(self):
        if self.front == None:
            print("There is nothing to dequeue")
            return

        p = self.front
        self.front = self.front.next
        del p
        print("Successfully dequeued")

    def display(self):
        if self.front == None:
            print("Queue is empty")
            return

        p = self.front
        i = 1
        while p is not None:
            print(f"{i}. {p.name} {p.age}")
            p = p.next
            i += 1


def menu():
    print("1. Enqueue")
    print("2. Dequeue")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    Q = ADTList()

    while True:
        choice = menu()
        if choice == 1:
            Q.enqueue(input("Enter your name: "), input("Enter your age: "))
        elif choice == 2:
            Q.dequeue()
        elif choice == 3:
            Q.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()
