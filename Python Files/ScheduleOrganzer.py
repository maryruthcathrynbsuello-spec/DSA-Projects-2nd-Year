from tkinter import *


def create_multi_gradient(canvas, width, height, colors):
    steps_per_color = height // (len(colors) - 1)

    for i in range(len(colors) - 1):
        c1 = colors[i]
        c2 = colors[i + 1]

        # Convert hex to RGB
        r1, g1, b1 = canvas.winfo_rgb(c1)
        r2, g2, b2 = canvas.winfo_rgb(c2)
        r1, g1, b1 = r1 // 256, g1 // 256, b1 // 256
        r2, g2, b2 = r2 // 256, g2 // 256, b2 // 256

        for y in range(steps_per_color):
            ratio = y / steps_per_color
            r = int(r1 + (r2 - r1) * ratio)
            g = int(g1 + (g2 - g1) * ratio)
            b = int(b1 + (b2 - b1) * ratio)
            color = f"#{r:02x}{g:02x}{b:02x}"
            canvas.create_line(0, y + i * steps_per_color, width, y + i * steps_per_color, fill=color)

colors = ["#D52D00", "#EF7627", "#FF9A56", "#FFFFFF", "#D162A4", "#B55690", "#A30262"]

# Tkinter setup
window = Tk()
window.geometry("420x420")
window.title("Schedule Organizer")

canvas = Canvas(window, width=420, height=420)
canvas.pack(fill="both", expand=True)

create_multi_gradient(canvas, 420, 420, colors)

window.mainloop()