
class Todo:
    def __init__(self):
        self.todos = []


    def add(self):
        def valid_time(time):
            if ":" not in time:
                return False
            if time[-2:] != "AM" and time[-2:] != "PM":
                return False
            parts = time[:-2].split(":")
            if len(parts) != 2:
                return Falsea
            try:
                hour = int(parts[0])
                minute = int(parts[1])
            except:
                return False
            if hour < 1 or hour > 12:
                return False
            if minute < 0 or minute > 59:
                return False
            return True

        allowed_months = ["January", "February", "March", "April", "May",
                          "June", "July", "August", "September", "October",
                          "November", "December"]
        Month = input("Enter the Month: ")
        if Month not in allowed_months:
            print("Invalid Month")
            return
        Day = int(input("Enter the Day: "))
        Year = int(input("Enter the Year: "))
        Time = input("Enter the Time: ")
        if not valid_time(Time):
            print("Invalid Time")
            return

        Task = input("Enter the Task: ")
        self.todos.append([Month, Day, Year, Time, Task])
        print("Successfully added!")


    def delete(self):
        task_name = input("Enter the task name: ")
        for todo in self.todos:
            if todo[4] == task_name:
                self.todos.remove(todo)
                print("Successfully deleted!")
                return
            print("Task not found!")

    def display(self):
        if self.todos == []:
            print("No Todos added!")
        else:
            print("\nYour Tasks:")
            for i in range(len(self.todos)):
                t = self.todos[i]
                print(f"{i+1}. {t[0]} {t[1]}, {t[2]} - {t[3]} - {t[4]}")


def menu():
    print("Welcome to Ruth Utot Schedule Organizer!")
    print("1. Add a Task")
    print("2. View all Task")
    print("3. Delete a Task")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    T = Todo()

    while True:
        choice = menu()
        if choice == 1:
            T.add()
        elif choice == 2:
            T.display()
        elif choice == 3:
            T.delete()
        elif choice == 4:
            print("Thank you for using Ruth Utot Schedule Organizer!")
            exit()
        else:
            print("Invalid choice!")


main()
