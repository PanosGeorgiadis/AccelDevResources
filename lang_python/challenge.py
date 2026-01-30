# Solve the following problem in python:

# Given the json string as an input write the json_to_item function so it generates the Item class. Json object given will have the following fields:
# 1. name: a stirng, the name of the item
# 2. value: a value of the item, which can be an integer, a string or a list of other Item objects

# Requirements:
# The methods to implement for the Item class:
# 1. sum_numeric: method should return a sum of all the integer values of items directly inside an item with a maching name (if values of such elements are containers, they will not be recursively followed). However if name is not provided the method should sum all the values recursively
# 2. If a name is given it will always be an item with a list of Items as a value.
# 3. get_by_name: returns the value of the Item by a name. A search should be recursive and look within all the nested containers.

import json
from typing import Union

class Item:
    def __init__(self, name: str, value: Union[int, str, list]):
        self.name = name
        self.value = value

    def sum_numeric(self, name: str = None) -> int:
        """
        Returns the sum of all integer values of items.
        If a name is provided, sums only integers directly inside the item with that name.
        """
        total = 0

        if name:
            # Look for the item with the matching name and sum its integer values directly inside
            if isinstance(self.value, list):
                for item in self.value:
                    if item.name == name and isinstance(item.value, list):
                        total += sum(sub_item.value for sub_item in item.value if isinstance(sub_item.value, int))
            return total

        # If no name is provided, recursively sum all integer values
        if isinstance(self.value, int):
            total += self.value
        elif isinstance(self.value, list):
            for item in self.value:
                if isinstance(item, Item):
                    total += item.sum_numeric()
        return total

    def get_by_name(self, name: str) -> Union[None, int, str, list]:
        """
        Returns the value of the Item with the given name, searching recursively.
        """
        if self.name == name:
            return self.value

        if isinstance(self.value, list):
            for item in self.value:
                if isinstance(item, Item):
                    result = item.get_by_name(name)
                    if result is not None:
                        return result
        return None

def json_to_item(json_string: str) -> Item:
    """
    Parses a JSON string and returns the corresponding Item object.
    """
    def parse_item(data: dict):
        name = data["name"]
        value = data["value"]

        if isinstance(value, list):
            value = [parse_item(sub_item) for sub_item in value]

        return Item(name, value)

    data : dict = json.loads(json_string)
    return parse_item(data)

# Example Usage
if __name__ == "__main__":
    json_input = '{"name": "root", "value": [{"name": "child1", "value": 5}, {"name": "child2", "value": [{"name": "grandchild", "value": 10}]}]}'
    root_item = json_to_item(json_input)

    print("Sum Numeric (recursive):", root_item.sum_numeric())  # Output: 15
    print("Get by Name (child2):", root_item.get_by_name("child2"))  # Output: [{"name": "grandchild", "value": 10}]
    print("Sum Numeric (child2):", root_item.sum_numeric("child2"))  # Output: 10