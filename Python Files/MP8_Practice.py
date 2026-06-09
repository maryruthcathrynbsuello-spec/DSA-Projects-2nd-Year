class Queue:
    def __init__(self):
        self.data = []
        self.Max = 15
        self.rear = -1
        self.front = 0
        self.count = 0

class ADTList:
    def __init__(self):
        self.Queue = Queue()

    def isempty(self):
        return self.Queue.count == 0
    def isfull(self):
        return self.Queue.count == self.Queue.Max

    def makenull(self):
        self.Queue.front = 0
        self.Queue.rear = -1
        self.Queue.count = 0

    def enqueue(self, item): # explain
        if self.isfull():
            print("Queue is full")
            return
        self.Queue.rear = (self.Queue.rear + 1) % self.Queue.Max
        if len(self.Queue.data) < self.Queue.Max:
            self.Queue.data.append(item)
        else:
            self.Queue.data[self.Queue.front] = item
        self.Queue.count += 1
        print("Successfully Enqueued")

    def dequeue(self): #explain
        if self.isempty():
            print("The Queue is empty")
            return
        item = self.Queue.data[self.Queue.front]
        self.Queue.front = (self.Queue.front + 1) % self.Queue.Max
        self.Queue.count -= 1
        print("Successfully Dequeued")

    def display(self):
        if self.isempty():
            print("Queue is empty")
            return
        print("The Queue Contains:")
        index = self.Queue.front
        for i in range(self.Queue.count):
            print(f"{self.Queue.data[index]}")
            index = (index + 1) % self.Queue.Max

def menu():
    print("1.Enqueue")
    print("2. Dequeue")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter Choice: "))
    return choice

def main():
    Q = ADTList()
    Q.makenull()

    while True:
        choice = menu()
        if choice == 1:
            x = int(input("Enter a number: "))
            Q.enqueue(x)
        elif choice == 2:
            Q.dequeue()
        elif choice == 3:
            Q.display()
        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()