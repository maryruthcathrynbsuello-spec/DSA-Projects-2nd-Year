MAX = 100

class Student:
    def __init__(self, name, q1, q2, q3):
        self.name = name
        self.q1 = q1
        self.q2 = q2
        self.q3 = q3
        self.average = (q1 + q2 + q3) / 3
        self.remarks = "PASSED" if self.average >= 75 else "FAILED"

    def get_display(self):
        return "{:<15} {:<10} {:<10} {:<10} {:<10.2f} {:<10}".format(
            self.name, self.q1, self.q2, self.q3, self.average, self.remarks
        )

student_list = []

def add_student():
    global student_list
    if len(student_list) == MAX:
        print("Record limit reached.")
        return
    name = input("Enter name: ")
    found = False
    for s in student_list:
        if s.name == name:
            found = True
    if found:
        print("Student already has a record.")
        return
    try:
        q1 = float(input("Enter Quiz 1 score: "))
        q2 = float(input("Enter Quiz 2 score: "))
        q3 = float(input("Enter Quiz 3 score: "))
    except ValueError:
        print("Please enter valid numbers for scores.")
        return
    new_student = Student(name, q1, q2, q3)
    student_list += [new_student]
    print("Record added.")

def delete_student():
    global student_list
    name = input("Enter name to delete: ")
    i = 0
    found = False
    new_list = []
    while i < len(student_list):
        if student_list[i].name != name:
            new_list += [student_list[i]]
        else:
            found = True
        i += 1
    if found:
        print("Record deleted.")
    else:
        print("Student not found.")
    student_list = new_list

def display_all_students():
    if not student_list:
        print("No records to display.")
        return
    print("{:<15} {:<10} {:<10} {:<10} {:<10} {:<10}".format("NAME", "QUIZ 1", "QUIZ 2", "QUIZ 3", "AVERAGE", "REMARKS"))
    for s in student_list:
        print(s.get_display())

def main():
    while True:
        print("\nMenu")
        print("1. Add a Record")
        print("2. Delete a Record")
        print("3. Display all")
        print("4. Exit")
        choice = input("Enter choice: ")
        if choice == "1":
            add_student()
        elif choice == "2":
            delete_student()
        elif choice == "3":
            display_all_students()
        elif choice == "4":
            break
        else:
            print("Invalid choice")

main()