# TYPES OF DEPENDENCY INJECTION IN PYTHON
#
# ** Constructor Injection **
# - dependencies passed into object via __init__
# - explicit, gives clarity

# dependency:
class EmailService:
    def send_email(self, message):
        print(f"Sending email: {message}")

# dependant:        
class UserController:
    def __init__(self, email_service):
        self.email_service = email_service  # Injected dependency
    def register_user(self, username):
        print(f"Registering user: {username}")
        self.email_service.send_email(f"Welcome, {username}!")

# client: injects the dependency
email_service = EmailService()
controller = UserController(email_service)

# ** Setter Injection **
# - dependencies set via dedicated setter methods
# - useful for 'optional' dependencies

# ** Interface Injection **
# - the dependency provides an injector method to the client
# - not common in Python


