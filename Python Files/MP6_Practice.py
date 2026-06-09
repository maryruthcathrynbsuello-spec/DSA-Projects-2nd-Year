import json

class Record:
    def __init__(self, name="", age=0):
        self.name = name
        self.age = age

class ListNode:
    def __init__(self):
        self.data = None
        self.next = None

class ADTList:
    def __init__(self):
        self.head = None

    # Save linked list to JSON
    def save_json(self, filename="records.json"):
        data = []
        p = self.head
        while p is not None:
            data.append({"name": p.data.name, "age": p.data.age})
            p = p.next

        with open(filename, "w") as file:
            json.dump(data, file, indent=4)
        print("Saved to file")

    # Load linked list from JSON
    def load_json(self, filename="records.json"):
        try:
            with open(filename, "r") as file:
                json_data = json.load(file)

            self.head = None  # Clear current list

            for rec in json_data:
                self.add(rec["name"], rec["age"])
            print("File Loaded")

        except FileNotFoundError:
            print("File not found. Starting with empty list.")

    def makenull(self):
        self.head = None

    # Add node to the end of the linked list
    def add(self, name, age):
        newNode = ListNode()
        newNode.data = Record(name, age)

        if self.head is None:
            self.head = newNode
            return

        p = self.head
        while p.next is not None:
            p = p.next
        p.next = newNode

    # Delete node by name
    def delete(self, name):
        if self.head is None:
            print("The list is empty")
            return

        p = self.head
        q = None

        while p is not None and p.data.name != name:
            q = p
            p = p.next

        if p is None:
            print("Data not found")
            return

        if p == self.head:
            self.head = p.next
        else:
            q.next = p.next

        del p
        print("Record deleted")

    # Display linked list
    def display(self):
        if self.head is None:
            print("The list is empty")
            return

        p = self.head
        i = 1
        while p is not None:
            print(f"{i} .) {p.data.name} {p.data.age}")
            p = p.next
            i += 1

# Menu function
def menu():
    print("\nMENU")
    print("1. Add")
    print("2. Delete")
    print("3. Display")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

# Main program
def main():
    L = ADTList()
    L.load_json("records.json")  # Load existing records

    while True:
        choice = menu()
        if choice == 1:
            name = input("Enter name: ")
            age = int(input("Enter age: "))
            L.add(name, age)
            L.save_json("records.json")
        elif choice == 2:
            name = input("Enter name to delete: ")
            L.delete(name)
            L.save_json("records.json")
        elif choice == 3:
            L.display()
        elif choice == 4:
            exit()
        else:
            print("Invalid choice")

main()