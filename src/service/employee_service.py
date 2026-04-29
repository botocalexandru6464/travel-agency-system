class EmployeeService:
    def __init__(self, employee_repo):
        self.employee_repo = employee_repo

    def login(self, username, password):
        return self.employee_repo.authenticate(username, password)