#!/bin/bash

#address file name 
FILE="address_book.txt"

#if not created create it
if [ ! -f "$FILE" ]; then 
    touch "$FILE" 
fi 

#showing the menu
show_menu(){
    echo "=========================================="
    echo "            ADDRESS BOOK RECORDS          "
    echo "=========================================="
    echo "          1. Search Address Book."
    echo "          2. Add Address Book Entry."
    echo "          3. Remove Address Book Entry."
    echo "          4. Quit"
    echo "=========================================="

    echo -n "Enter your Choice: "
}

#function to add an entry
search_entry(){
    echo -n "Enter the name or ID to search: "
    read entry

    echo
    echo "Search Results :: "
    grep -i "$entry" "$FILE"

    #if not found then tell the user about it
    if [ $? -ne 0 ]; then
        echo "No Records with this Credential."
    fi

}

#function to add an entry
add_entry(){
    echo -n "Enter the ID: "
    read id
    #check if the ID already exists in the records
    grep -q "^$id;" "$FILE"
    if [ $? -eq 0 ]; then
        echo "Enter an UNIQUE ID. This ID exists in the records."
        return
    fi

    echo -n "Enter the name: "
    read name
    echo -n "Enter the phone number: "
    read phone

    echo "$id;$name;$phone" >> "$FILE"
    echo "Record Added Successfully"
}

#function to remove an entry
remove_entry(){
    echo -n "Enter the name or ID to remove: "
    read entry
    
    grep -i -v "$entry" "$FILE" > temp.txt
    mv temp.txt "$FILE"
    echo "Record removed successfully. (if existed)"
}

#main program 
while true
    do 
        show_menu
        read choice

        case "$choice" in 
            1) search_entry ;;
            2) add_entry ;;
            3) remove_entry ;;
            4) echo "Exiting Program...."; exit 0;;
            *) echo "Invalid Choice. Enter correctly. " ;;
        esac
        echo
    done    