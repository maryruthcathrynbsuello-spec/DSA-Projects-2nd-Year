student_records = {}

def calcRec(quiz1, quiz2, quiz3):
    average = (quiz1 + quiz2 + quiz3) / 3
    return "Passed" if average >= 75 else "Failed"

def load_records():
    try:
        with open("student_records.txt", "r") as f:
            for line in f:
                name, q1, q2, q3, remarks = line.strip().split(',')
                student_records[name] = {
                    'Quiz 1': float(q1),
                    'Quiz 2': float(q2),
                    'Quiz 3': float(q3),
                    'Remarks': remarks
                }
    except FileNotFoundError:
        pass

def save_records():
    with open("student_records.txt", "w") as f:
        for name, data in student_records.items():
            f.write(f"{name},{data['Quiz 1']},{data['Quiz 2']},{data['Quiz 3']},{data['Remarks']}\n")

def addRec():
    name = input("Enter Student Name: ")
    if name in student_records:
        print("Student already has a record!")
    else:
        try:
            quiz1 = float(input("Enter Quiz 1 Score: "))
            quiz2 = float(input("Enter Quiz 2 Score: "))
            quiz3 = float(input("Enter Quiz 3 Score: "))
            remarks = calcRec(quiz1, quiz2, quiz3)
            student_records[name] = {
                'Quiz 1': quiz1,
                'Quiz 2': quiz2,
                'Quiz 3': quiz3,
                'Remarks': remarks
            }
            save_records()
            print("Record added successfully.")
        except ValueError:
            print("Invalid input! Please enter numeric quiz scores.")
    input("\nPress Enter to continue...")

def upRec():
    name = input("Enter Student Name to update: ")
    if name in student_records:
        try:
            quiz1 = float(input("Enter New Quiz 1 Score: "))
            quiz2 = float(input("Enter New Quiz 2 Score: "))
            quiz3 = float(input("Enter New Quiz 3 Score: "))
            remarks = calcRec(quiz1, quiz2, quiz3)
            student_records[name] = {
                'Quiz 1': quiz1,
                'Quiz 2': quiz2,
                'Quiz 3': quiz3,
                'Remarks': remarks
            }
            save_records()
            print("Record updated successfully.")
        except ValueError:
            print("Invalid input! Please enter numeric quiz scores.")
    else:
        print("Student not found.")
    input("\nPress Enter to continue...")

def delRec():
    name = input("Enter Student Name to delete: ")
    if name in student_records:
        del student_records[name]
        save_records()
        print("Record deleted successfully.")
    else:
        print("Student not found.")
    input("\nPress Enter to continue...")

def dispRec():
    name = input("Enter Student Name to display: ")
    if name in student_records:
        print(f"\n{name}'s Record:")
        for key, value in student_records[name].items():
            print(f"{key}: {value}")
    else:
        print("Student not found.")
    input("\nPress Enter to continue...")

def dispAll():
    if student_records:
        print("\n{:<20} {:<10} {:<10} {:<10} {:<10}".format("Name", "Quiz 1", "Quiz 2", "Quiz 3", "Remarks"))
        print("-" * 60)
        for name, record in student_records.items():
            print("{:<20} {:<10} {:<10} {:<10} {:<10}".format(
                name,
                record['Quiz 1'],
                record['Quiz 2'],
                record['Quiz 3'],
                record['Remarks']
            ))
    else:
        print("No records to display.")
    input("\nPress Enter to continue...")

def main():
    load_records()
    while True:
        print("\n----- Student Quiz Record Menu (Plain Text) -----")
        print("1. Add a Record")
        print("2. Update a Record")
        print("3. Delete a Record")
        print("4. Display a Record")
        print("5. Display All Records")
        print("6. Exit")

        choice = input("Enter your choice (1-6): ")

        match choice:
            case '1':
                addRec()
            case '2':
                upRec()
            case '3':
                delRec()
            case '4':
                dispRec()
            case '5':
                dispAll()
            case '6':
                print("Exit successful")
                break
            case _:
                print("Invalid choice. Please try again.")
                input("\nPress Enter to continue...")

if __name__ == "__main__":
    main()