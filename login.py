def login(username: str, password: str) -> bool:
    """Return True if the credentials match."""
    valid_username = "admin"
    valid_password = "password"
    return username == valid_username and password == valid_password


if __name__ == "__main__":
    attempts = 3

    while attempts > 0:
        username = input("Username: ")
        password = input("Password: ")

        if login(username, password):
            print("Login successful!")
            break

        attempts -= 1
        if attempts:
            print(f"Invalid credentials. {attempts} attempt(s) remaining.")
        else:
            print("Login failed. No attempts remaining.")
