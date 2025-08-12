import openpyxl

path = "/Users/hakonstoren/Documents/python_test.xlsx"

wb_obj = openpyxl.load_workbook(path)
sheet_obj = wb_obj.active

cell_obj = sheet_obj.cell(1, 1)

cell_obj.value = "test"

wb_obj.save(path)

print(cell_obj.value)
