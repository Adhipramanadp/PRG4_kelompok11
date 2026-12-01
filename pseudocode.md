PROGRAM InventoryManagement

BEGIN

DECLARE

  STRUCT Item: code, name, category (string), price, stock (integer)

  CONSTANT MAX <- 100

  data[MAX] : array of Item

  count <- 0



//-------------------- FILE --------------------

FUNCTION saveData()

  open "inventaris.txt" for writing

  FOR i <- 0 TO count - 1

    write data[i].code | name | category | price | stock

  close file



FUNCTION loadData()

  count <- 0

  open "inventaris.txt" for reading

  IF file does not exist THEN RETURN

  WHILE not end of file

    read one line, split by '|'

    fill data[count]

    count <- count + 1

  close file



//-------------------- CRUD --------------------

FUNCTION addItem()

  IF count >= MAX THEN print "Data is full"; RETURN

  read code

  FOR i <- 0 TO count - 1

    IF data[i].code = code THEN print "Code already exists"; RETURN

  read name, category, price, stock

  IF price < 0 OR stock < 0 THEN print "Invalid input"; RETURN

  data[count] <- new item

  count <- count + 1

  print "Item added successfully"



FUNCTION displayItems()

  IF count = 0 THEN print "No data"; RETURN

  FOR i <- 0 TO count - 1

    print data[i] as a table row



FUNCTION editItem()

  read code

  idx <- linearSearchByCode(code)

  IF idx = -1 THEN print "Item not found"; RETURN

  read new name, category, price, stock

  IF price < 0 OR stock < 0 THEN print "Invalid input"; RETURN

  data[idx] <- updated values

  print "Item updated"



FUNCTION deleteItem()

  read code

  idx <- linearSearchByCode(code)

  IF idx = -1 THEN print "Item not found"; RETURN

  FOR i <- idx TO count - 2

    data[i] <- data[i + 1]

  count <- count - 1

  print "Item deleted successfully"



//-------------------- SEARCH --------------------

FUNCTION linearSearchByCode(code)

  FOR i <- 0 TO count - 1

    IF data[i].code = code THEN RETURN i

  RETURN -1



FUNCTION linearSearchByName(name)

  FOR i <- 0 TO count - 1

    IF data[i].name = name THEN RETURN i

  RETURN -1



FUNCTION binarySearch(code, left, right)        // recursive

  IF left > right THEN RETURN -1

  mid <- (left + right) / 2

  IF data[mid].code = code THEN RETURN mid

  IF code < data[mid].code THEN

    RETURN binarySearch(code, left, mid - 1)

  ELSE

    RETURN binarySearch(code, mid + 1, right)



FUNCTION searchItem()

  print "1) By name (linear)  2) By code (binary)"

  read option

  IF option = 1 THEN

    read name

    idx <- linearSearchByName(name)

  ELSE IF option = 2 THEN

    sortItems by code ascending

    read code

    idx <- binarySearch(code, 0, count - 1)

  ELSE

    print "Invalid option"; RETURN

  IF idx = -1 THEN print "Item not found"

  ELSE print data[idx]



//-------------------- SORT --------------------

FUNCTION sortItems(criteria, ascending)         // selection sort

  FOR i <- 0 TO count - 2

    best <- i

    FOR j <- i + 1 TO count - 1

      IF compare(data[j], data[best], criteria, ascending) THEN

        best <- j

    IF best != i THEN swap data[i] and data[best]

  // compare() checks name, price, or stock based on criteria,

  // using < for ascending and > for descending



//-------------------- TRANSACTION & REPORT --------------------

FUNCTION stockTransaction()

  read code

  idx <- linearSearchByCode(code)

  IF idx = -1 THEN print "Item not found"; RETURN

  print "1) Stock In  2) Stock Out"

  read option, qty

  IF qty <= 0 THEN print "Invalid quantity"; RETURN

  IF option = 1 THEN

    data[idx].stock <- data[idx].stock + qty

  ELSE IF option = 2 THEN

    IF qty > data[idx].stock THEN print "Insufficient stock"

    ELSE data[idx].stock <- data[idx].stock - qty

  ELSE

    print "Invalid option"



FUNCTION totalValue(idx)

  IF idx = count THEN RETURN 0

  RETURN (data[idx].price * data[idx].stock) + totalValue(idx + 1)



FUNCTION report()

  read limit

  print "Low stock items:"

  FOR i <- 0 TO count - 1

    IF data[i].stock <= limit THEN print data[i]

  print "Total inventory value: " + totalValue(0)



MAIN

  loadData()

  DO

    print menu

    read choice

    SWITCH choice

      CASE 1: addItem()

      CASE 2: displayItems()

      CASE 3: editItem()

      CASE 4: deleteItem()

      CASE 5: searchItem()

      CASE 6: read criteria, ascending; sortItems(criteria, ascending)

      CASE 7: stockTransaction()

      CASE 8: report()

      CASE 0: saveData(); print "Goodbye"

      DEFAULT: print "Invalid choice"

  WHILE choice != 0

END
