class Node:
    def __init__(self,data):
        self.data = data
        self.next = None

class ADTList:
    def __init__(self):
        self.rear = None
        self.front = None

    def enqueue(self, data):
        newNode = Node(data)

        if self.rear == None:
            self.rear = self.front = newNode
        else:
            self.rear.next = newNode
            self.rear = newNode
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
            print(f"{i}. {p.data}")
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
    Q.makenull()

    while True:
        choice = menu()
        if choice == 1:
            Q.enqueue(input("Enter data to enqueue: "))
        elif choice == 2:
            Q.dequeue()
        elif choice == 3:
            Q.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()

