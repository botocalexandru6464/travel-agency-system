class Employee:
    def __init__(self, id=None, username=None, password_hash=None, name=None):
        self.id = id
        self.username = username
        self.password_hash = password_hash
        self.name = name