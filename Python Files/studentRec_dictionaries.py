MAX = 5
student_records = []

def calc_remarks(q1, q2, q3):
    average = (q1 + q2 + q3) / 3
    if average >= 75:
        return "PASSED"
    else:
        return "FAILED"

def load_records():
    global student_records
    try:
        file = open("student_records.txt", "r")
        lines = file.readlines()
        file.close()
        student_records = []
        for line in lines:
            parts = line.strip().split(',')
            if len(parts) == 5:
                name = parts[0]
                q1 = float(parts[1])
                q2 = float(parts[2])
                q3 = float(parts[3])
                remarks = parts[4]
                student_records += [{"name": name, "quiz1": q1, "quiz2": q2, "quiz3": q3, "remarks": remarks}]
    except FileNotFoundError:
        student_records = []

def save_records():
    global student_records
    file = open("student_records.txt", "w")
    i = 0
    while i < len(student_records):
        rec = student_records[i]
        line = rec["name"] + "," + str(rec["quiz1"]) + "," + str(rec["quiz2"]) + "," + str(rec["quiz3"]) + "," + rec["remarks"] + "\n"
        file.write(line)
        i += 1
    file.close()

def add_record():
    global student_records
    if len(student_records) == MAX:
        print("Records full.")
        return
    name = input("Enter Student Name: ")
    i = 0
    while i < len(student_records):
        if student_records[i]["name"] == name:
            print("Student already has a record.")
            return
        i += 1
    try:
        q1 = float(input("Enter Quiz 1 score: "))
        q2 = float(input("Enter Quiz 2 score: "))
        q3 = float(input("Enter Quiz 3 score: "))
    except:
        print("Invalid input. Scores must be numbers.")
        return
    remarks = calc_remarks(q1, q2, q3)
    student_records += [{"name": name, "quiz1": q1, "quiz2": q2, "quiz3": q3, "remarks": remarks}]
    save_records()
    print("Record added.")

def delete_record():
    global student_records
    name = input("Enter Student Name to delete: ")
    i = 0
    found = False
    new_list = []
    while i < len(student_records):
        if student_records[i]["name"] != name:
            new_list += [student_records[i]]
        else:
            found = True
        i += 1
    if found:
        student_records = new_list
        save_records()
        print("Record deleted.")
    else:
        print("Student not found.")

def display_all():
    global student_records
    if len(student_records) == 0:
        print("No records to display.")
        return
    print("\n{:<15} {:<8} {:<8} {:<8} {:<8}".format("NAME", "QUIZ 1", "QUIZ 2", "QUIZ 3", "REMARKS"))
    print("-" * 50)
    i = 0
    while i < len(student_records):
        rec = student_records[i]
        print("{:<15} {:<8} {:<8} {:<8} {:<8}".format(rec["name"], rec["quiz1"], rec["quiz2"], rec["quiz3"], rec["remarks"]))
        i += 1

def main():
    load_records()
    while True:
        print("\nMENU")
        print("1. Add a Record")
        print("2. Delete a Record")
        print("3. Display all Records")
        print("4. Exit")
        choice = input("Choose: ")
        if choice == '1':
            add_record()
        elif choice == '2':
            delete_record()
        elif choice == '3':
            display_all()
        elif choice == '4':
            print("Exiting...")
            break
        else:
            print("Invalid choice.")

if __name__ == "__main__":
    main()