#!/bin/bash

FILE="phoneBook.txt"

if [ ! -f FILE ]; then
    touch "$FILE"
fi

showMenu(){
    echo "==============PHONEBOOK=============="
    echo "====================================="
    echo "1.Add New Entry"
    echo "2.Search Entry. "
    echo "3.Sort the Book by Last Name"
    echo "4.Delete an Entry"
    echo "5.Display All Entries"
    echo "6.Exit"
    echo "====================================="

    echo -n "Enter your Choice: "
}

addEntry(){
    echo "Enter the first Name: "
    read fname
    echo "Enter the last Name: "
    read lname
    echo "Enter the phone number: "
    read phone

    echo -e "$fname\t$lname\t$phone" >> "$FILE" 
    echo "ADDED SUCCESSFULLY."

}

searchPhone(){
    echo "Enter the name or phone to Search: "
    read entry
    echo "Search Results"
    grep -i "$entry" "$FILE" || echo "NO MATCH FOUND."
}

sortPhoneBook(){
    echo "Sorting the PhoneBook by Last Name"
    sort -k2 "$FILE" -o "$FILE"
    echo "✅ Sorted successfully!"
}

deleteEntry(){
    echo "Enter the ID or name to delete: " 
    read entry
    grep -i -v "$entry" "$FILE" > temp.txt && mv temp.txt "$FILE"
    echo "🗑️ Entry deleted successfully (if it existed)."
}

while true 
do
    showMenu 
    read choice 
    case "$choice" in 
        1)addEntry ;;
        2)searchPhone ;;
        3)sortPhoneBook ;;
        4)deleteEntry ;;
        5)echo "Displaying PhoneBook Entries: "; cat "$FILE" ;;
        6)echo "Exiting..."; exit 0 ;;
        *)echo "Invalid choice" ;;
    esac
done



