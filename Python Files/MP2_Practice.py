class Record:
    def __init__(self, name="", age=0):
        self.name = name
        self.age = age


class List:
    def __init__(self):
        self.Max = 15
        self.data = []
        self.last = -1


class ADTList:
    def __init__(self):
        self.l = List()

    def locate(self, name):
        for i in range(0, self.l.last + 1):
            if self.l.data[i].name == name:
                return i
        return -1

    def is_full(self):
        return self.l.last == self.l.Max - 1

    def is_empty(self):
        return self.l.last == -1

    def add(self, name, age):
        if self.is_full():
            print("The list is full")
            return

        # check if duplicate
        if self.locate(name) != -1:
            print("The name is already in the list")
            return

        # append new record
        self.l.data.append(Record(name, age))
        self.l.last += 1
        print("Successfully added to the list")

    def delete(self, name):
        if self.is_empty():
            print("There is nothing to delete")
            return

        p = self.locate(name)

        if p != -1:
            for i in range(p, self.l.last):
                self.l.data[i] = self.l.data[i + 1]
            self.l.data.pop()
            self.l.last -= 1
            print("Successfully deleted from the list")
        else:
            print("The name is not found")

    def display(self):
        if self.is_empty():
            print("The list is empty")
            return

        print("\nThe list contains:")
        print("No.   Name        Age   Remarks")
        print("--------------------------------")
        for i in range(0, self.l.last + 1):
            record = self.l.data[i]
            remarks = "Minor" if record.age < 18 else "Adult"
            print(f"{i + 1: <5} {record.name: <10} {record.age: <5} {remarks}")
        print()


def menu():
    print("\nMENU")
    print("1. Add a record")
    print("2. Delete a record")
    print("3. Display the list")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice


def main():
    L = ADTList()

    while True:
        choice = menu()

        if choice == 1:
            name = input("Enter name: ")
            age = int(input("Enter age: "))
            L.add(name, age)

        elif choice == 2:
            name = input("Enter name to delete: ")
            L.delete(name)

        elif choice == 3:
            L.display()

        elif choice == 4:
            print("Goodbye!")
            break

        else:
            print("Invalid choice.")


main()