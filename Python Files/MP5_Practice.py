import json

class Record:
    def __init__(self, name = "", age = 0):
        self.name = name
        self.age = age

    def to_dict(self):
        return {"name": self.name, "age": self.age}

class ADTList:
    def __init__(self):
        self.data = []
        self.Max = 15

    def isfull(self):
        return len(self.data) >= self.Max

    def isempty(self):
        return len(self.data) == 0

    def locate(self, name):
        for i in range(len(self.data)):
            if self.data[i].name == name:
                return i
        return -1

    def add(self, name, age):
        if self.isfull():
            print("The record is full")
            return

        if self.locate(name) != -1:
            print("The record already exists")
            return

        self.data.append(Record(name, age))
        print("Record Added")

    def delete(self, name):
        if self.isempty():
            print("The list is empty")
            return

        for i in range(len(self.data)):
            if self.data[i].name == name:
                self.data.pop(i)
                print("Record Deleted")
                return

    def display(self):
        if self.isempty():
            print("The list is empty")
            return

        print("Name  Age")
        p = 1
        for i in range(len(self.data)):
            print(f"{p} .){self.data[i].name}, {self.data[i].age}")
            p += 1

    def save_json(self, filename):
        json_data = [rec.to_dict() for rec in self.data]
        with open(filename, "w") as f:
            json.dump(json_data, f)

        print ("Saved to file.")

    def load_json(self, filename):
        try:
            with open(filename, "r") as f:
                json_data = json.load(f)
            self.data = [Record(d["name"], d["age"]) for d in json_data]
            print("File loaded.")

        except FileNotFoundError:
            print("File not found.")

def menu():
    print("1. Add")
    print("2. Delete")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    L = ADTList()
    L.load_json("records.json")

    while True:
        choice = menu()
        if choice == 1:
            name = input("Enter your name: ")
            age = int(input("Enter your age: "))
            L.add(name, age)
            L.save_json("records.json")

        elif choice == 2:
            name = input("Enter your name: ")
            L.delete(name)
            L.save_json("records.json")

        elif choice == 3:
            L.display()

        elif choice == 4:
            exit()

        else:
            print("Invalid choice")

main()

