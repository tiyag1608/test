name_of_variable=10
print(name_of_variable , id(name_of_variable))
name_of_variable=15
print(name_of_variable , id(name_of_variable))

x=7
y=x 
print(y+1),print(x)
fname="tiya"
print(fname[1])

username = "yayayy"
password=input("enter your password ")

if username == "yayayy":
    if password =="password":
        print("you are authenticated")
    elif password=="yess":
        print("you are not authenticated")   


# user=input("Enter your Username: ")
# password=input("Enter your password: ")

if id(x)==a and id(y)==b:
    print("You are authenticated.")
else:
    print("Wrong username or password.")

#while loop:

correct_otp = "230505"
limit = 0

while limit < 3:
    otp = input("Enter your OTP: ")
    if otp == correct_otp:
        print("You have logged in successfully")
        break
    else:
        print("Try again")
        limit += 1

if limit == 3:
    print("Maximum attempts reached. Access denied.")

