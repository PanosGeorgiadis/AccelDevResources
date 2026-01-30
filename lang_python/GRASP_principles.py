# To apply GRASP (General Responsibility Assignment Software Principles) principles in Python,
# you need to focus on effectively assigning responsibilities to classes and objects. Here’s a
# brief overview of key GRASP principles and how you might implement them in Python:


# 1.	Information Expert
# •	Assign responsibility to the class that has the required information to fulfill it.
# •	Example: If a Transaction class needs to calculate totals, it should have access to its items, rather than delegating this to another class.


class Transaction:
    def __init__(self):
        self.items = []

    def add_item(self, item):
        self.items.append(item)

    def total(self):
        return sum(item.price for item in self.items)

# 2.	Creator
# •	Assign responsibility for creating an instance of a class to a class that aggregates or contains it.
# •	Example: A ShoppingCart can create Item instances that it contains.

class ShoppingCart:
    def create_item(self, name, price):
        return Item(name, price)

# 3.	Controller:
# •	Assign the responsibility of handling the user input and coordinating tasks to a controller class.
# •	Example: An OrderController class can manage order processes.

class OrderController:
    def process_order(self, cart):
        # logic to process the order based on the shopping cart
        pass

# 4.	Low Coupling:
# •	Aim for low dependencies between classes to enhance maintainability.
# •	Use interfaces or abstract classes if necessary to reduce tight coupling.

from abc import ABC, abstractmethod


class Payment(ABC):
    @abstractmethod
    def pay(self, amount):
        pass

class PaypalPayment(Payment):
    def pay(self, amount):
        # Logic for PayPal payment
        pass

# 5.	High Cohesion:
# •	Keep related responsibilities within a single class or module to ensure clarity and maintainability
# •	Example: assign a set of methods to cohesive classes

def create_order():
    pass
def register_user():
    pass
def delete_user():
    pass
def login_user():
    pass
def cancel_order():
    pass
def update_order_status():
    pass

#  ==>

class UserAccountManager:

    def register_user(self):
        pass
    def delete_user(self):
        pass
    def login_user(self):
        pass

class OrderProcessor:

    def create_order(self, user, order):
        pass
    def cancel_order(self, user, orderId):
        pass
    def update_order_status(self, orderId):
        pass
