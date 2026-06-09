class Record:
    def __init__(self, name="", age=0):
        self.name = name
        self.age = age


class List:
    def __init__(self):
        self.data = Record()
        self.next = None


class ADTLink:
    def __init__(self):
        self.head = None

    def add(self, name, age):
        newNode = List()
        newNode.data = Record(name, age)

        if self.head is None:
            self.head = newNode
            return

        p = self.head
        while p.next is not None:
            p = p.next

        p.next = newNode

    def delete(self, name):
        if self.head is None:
            print("The List is Empty")
            return

        p = self.head
        q = None

        while p is not None and p.data.name != name:
            q = p
            p = p.next

        if p is None:
            print("Data not Found")
            return

        if p == self.head:
            self.head = p.next
        else:
            q.next = p.next

        del p

    def saveFile(self):
        try:
            with open("MP7Record.txt", "w") as file:
                p = self.head
                while p is not None:
                    file.write(f"{p.data.name},{p.data.age}\n")
                    p = p.next
        except FileNotFoundError:
            print("File not Found")

    def load_from_file(self):
        try:
            with open("MP7Record.txt", "r") as file:
                for line in file:
                    name, age = line.strip().split(",")
                    self.add(name, int(age))
        except FileNotFoundError:
            pass

    def display(self):
        if self.head is None:
            print("The List is Empty")
            return

        p = self.head
        i = 1

        while p is not None:
            print(f"{i}. {p.data.name} {p.data.age}")
            p = p.next
            i += 1


def menu():
    print("1.Add")
    print("2.Delete")
    print("3.Display")
    print("4. Exit")
    return int(input("Enter Choice: "))


def main():
    L = ADTLink()
    L.load_from_file()

    while True:
        choice = menu()
        if choice == 1:
            name = input("Enter Name: ")
            age = int(input("Enter Age: "))
            L.add(name, age)
            L.saveFile()

        elif choice == 2:
            name = input("Enter Name: ")
            L.delete(name)

        elif choice == 3:
            L.display()

        elif choice == 4:
            print("Exited")
            break

        else:
            print("Invalid Choice")


main()