# **VineyardLedger**(Project/Stage Name)

A command-line vineyard management system written in C. It lets users track vineyard plots across different locations — storing details like grape variety, plot area, and damage percentage — with persistent file-based storage.

# **🍇 Vineyard Manager**(Project Design)
A lightweight command-line CRUD application written in C for managing vineyard plot records. Data is persisted to a local .dat file using a pipe-delimited format.

---
**Features**

Add, modify, and delete vineyard records

List all records or filter by location or grape variety

Persistent storage via vineyards.dat (auto-loaded on startup, auto-saved on changes)

Supports up to 200 r

---
**Data Structure**
```
Each record is a Vineyard struct with the following fields:

Field	Type	-Description

location	-string (50)	Geographic region (e.g. Tokaj, Eger)
site	-string (50)	Site identifier
plot	-string (50)	Plot code
grape	-string (50)	Grape variety name
area	-int	Area in square fathoms
type	-string (50)	Type of damage/condition
damage	-int	Damage percentage (0–100)

Functions

Function	Description
trim(char *s)	-Strips trailing newlines, carriage returns, and spaces from a string
readstr(prompt, buf, size)	-Prompts the user and reads a string input safely via fgets
readint(prompt)	-Prompts the user and reads an integer input via fgets + strtol
load()	-Reads all records from vineyards.dat into the in-memory db[] array on startup
save()	-Writes the entire db[] array back to vineyards.dat after any modification
print_record(int i)	-Prints a single formatted record with its 1-based index
fill(Vineyard *v)	-Interactively prompts the user to fill all fields of a Vineyard struct
add()	-Appends a new record to db[] and saves
modify()	-Overwrites an existing record by 1-based index and saves
delete()	-Removes a record by index, shifts remaining records down, and saves
list_all()	-Prints all records in the database
list_location()	-Filters and prints records matching a given location (case-insensitive)
list_grape()	-Filters and prints records matching a given grape variety (case-insensitive)
main()	-Entry point — loads data and runs the interactive menu loop
```
**Menu Options**
1. Add
2. Modify
3. Delete
4. List all
5. List by location
6. List by grape
0. Exit
   
<img width="158" height="125" alt="image" src="https://github.com/user-attachments/assets/408321b3-24a4-49bf-afdd-9de6f640f5c9" />

---
Data File Format (vineyards.dat)

Records are stored one per line, pipe-delimited:

```
Tokaj|East K3|K3|Furmint|750|Drying|60
```

---
**Build & Run**
```
gcc vineyard.c -o vineyard
./vineyard
```

---
**Built with** 
C 
GCC
File I/O (pipe-delimited flat-file storage)

