from docx import Document
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.section import WD_SECTION
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT
from pathlib import Path

OUT = Path('Notice_Board_Simulation_Proposal_Samyak_Raj_Subedi.docx')
LOGO = Path('proposal_assets/everest-college-logo.png')

navy = '12355B'
blue = '1D5D9B'
gray = '555555'

def set_cell_shading(cell, fill):
    tcPr = cell._tc.get_or_add_tcPr(); shd = OxmlElement('w:shd'); shd.set(qn('w:fill'), fill); tcPr.append(shd)

def set_cell_margin(cell, top=110, start=130, bottom=110, end=130):
    tc = cell._tc; tcPr = tc.get_or_add_tcPr(); tcMar = tcPr.first_child_found_in('w:tcMar')
    if tcMar is None: tcMar = OxmlElement('w:tcMar'); tcPr.append(tcMar)
    for side, value in [('top',top),('start',start),('bottom',bottom),('end',end)]:
        node = tcMar.find(qn('w:'+side))
        if node is None: node = OxmlElement('w:'+side); tcMar.append(node)
        node.set(qn('w:w'), str(value)); node.set(qn('w:type'), 'dxa')

def set_font(run, size=None, bold=None, color=None, italic=None):
    run.font.name = 'Aptos'; run._element.rPr.rFonts.set(qn('w:ascii'), 'Aptos'); run._element.rPr.rFonts.set(qn('w:hAnsi'), 'Aptos')
    if size: run.font.size = Pt(size)
    if bold is not None: run.bold = bold
    if color: run.font.color.rgb = RGBColor.from_string(color)
    if italic is not None: run.italic = italic

def add_text(doc, text, size=11, bold=False, color='000000', alignment=None, before=0, after=6, italic=False):
    p = doc.add_paragraph(); p.paragraph_format.space_before = Pt(before); p.paragraph_format.space_after = Pt(after); p.paragraph_format.line_spacing = 1.08
    if alignment is not None: p.alignment = alignment
    r = p.add_run(text); set_font(r,size,bold,color,italic); return p

def add_heading(doc, text):
    p = doc.add_paragraph(); p.paragraph_format.space_before = Pt(6); p.paragraph_format.space_after = Pt(3); p.paragraph_format.keep_with_next = True
    r=p.add_run(text); set_font(r,12,True,navy); return p

doc = Document()
sec = doc.sections[0]
sec.page_width, sec.page_height = Inches(8.5), Inches(11)
sec.top_margin, sec.bottom_margin = Inches(.62), Inches(.62)
sec.left_margin, sec.right_margin = Inches(.72), Inches(.72)

styles=doc.styles
styles['Normal'].font.name='Aptos'; styles['Normal']._element.rPr.rFonts.set(qn('w:ascii'),'Aptos'); styles['Normal']._element.rPr.rFonts.set(qn('w:hAnsi'),'Aptos'); styles['Normal'].font.size=Pt(10.5)

# Cover page
p=doc.add_paragraph(); p.alignment=WD_ALIGN_PARAGRAPH.CENTER; p.paragraph_format.space_before=Pt(12); p.paragraph_format.space_after=Pt(7)
p.add_run().add_picture(str(LOGO), width=Inches(1.25))
add_text(doc,'NEW EVEREST COLLEGE',17,True,navy,WD_ALIGN_PARAGRAPH.CENTER,after=2)
add_text(doc,'Biratnagar-5, Morang, Nepal',10.5,False,gray,WD_ALIGN_PARAGRAPH.CENTER,after=12)
add_text(doc,'KATHMANDU UNIVERSITY AFFILIATED',10.5,True,blue,WD_ALIGN_PARAGRAPH.CENTER,after=34)
add_text(doc,'PROJECT PROPOSAL',15,True,navy,WD_ALIGN_PARAGRAPH.CENTER,after=9)
add_text(doc,'College Notice Board Simulation',25,True,'000000',WD_ALIGN_PARAGRAPH.CENTER,after=8)
add_text(doc,'A C11 command-line system for organized college announcements',11,False,gray,WD_ALIGN_PARAGRAPH.CENTER,after=34,italic=True)

table=doc.add_table(rows=4, cols=2); table.autofit=False
table.columns[0].width=Inches(2.25); table.columns[1].width=Inches(4.55)
labels=[('Submitted by','Samyak Raj Subedi'),('Program','Bachelor of Information Technology (BIT)'),('Semester','First Semester'),('Academic purpose','Semester Project')]
for row,(lab,val) in zip(table.rows,labels):
    row.cells[0].width=Inches(2.25); row.cells[1].width=Inches(4.55)
    for cell in row.cells:
        set_cell_margin(cell); cell.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
    # Keep the metadata table visually consistent with the white cover page.
    set_cell_shading(row.cells[0],'FFFFFF')
    set_cell_shading(row.cells[1],'FFFFFF')
    p0=row.cells[0].paragraphs[0]; p0.paragraph_format.space_after=Pt(0); r=p0.add_run(lab); set_font(r,10,True,navy)
    p1=row.cells[1].paragraphs[0]; p1.paragraph_format.space_after=Pt(0); r=p1.add_run(val); set_font(r,10,False,'222222')

add_text(doc,'Submitted in partial fulfillment of the First Semester project requirement.',9.5,False,gray,WD_ALIGN_PARAGRAPH.CENTER,before=27,after=0)

doc.add_page_break()

# Body page
add_text(doc,'College Notice Board Simulation',19,True,navy,after=2)
add_text(doc,'First Semester Project Proposal',10.5,False,gray,after=8)

add_heading(doc,'1. Introduction and Problem Statement')
add_text(doc,'College announcements are often shared through notice boards or informal channels, which makes it difficult to keep information organized, current, and accessible to the right people. This project proposes a simple computer-based notice board simulation where authorized administrators can publish notices and students can view them through separate role-based menus.',10.5,after=6)

add_heading(doc,'2. Project Objective')
add_text(doc,'The main objective is to build a modular C program that demonstrates programming fundamentals, file handling, user authentication, and structured data management in a practical college context. The system will make notice creation, viewing, updating, sorting, and record storage easier to understand and manage.',10.5,after=6)

add_heading(doc,'3. Proposed System and Scope')
bullets=[
'Initial administrator setup and secure login flow for administrator and student accounts.',
'Separate dashboards: administrators manage notices and student accounts; students have read-only notice access and can change their own password.',
'Create, view, search by ID, update, delete, and sort notices by creation or update date.',
'Store users and notices in CSV files so data remains available after the program closes.',
'Handle commas and quotation marks in notice text through CSV parsing and escaping.'
]
for item in bullets:
    p=doc.add_paragraph(style='List Bullet'); p.paragraph_format.space_after=Pt(1); p.paragraph_format.line_spacing=1.02
    r=p.add_run(item); set_font(r,10.2,False,'222222')

add_heading(doc,'4. Technical Outline')
add_text(doc,'The application is written in C11 and organized into focused modules for authentication, users, notices, storage, administrator functions, student functions, and utilities. Data is maintained in users.csv and notices.csv. Each notice includes an ID, title, description, creation time, and update time. During updates or deletions, the program writes a temporary CSV and replaces the original only after a successful write, reducing the risk of incomplete data files.',10.5,after=6)

add_heading(doc,'5. Expected Outcome and Learning Value')
add_text(doc,'The final result will be a working console application that simulates the essential workflow of a college notice board. Through this project, I will apply concepts of functions, arrays, structures, file operations, input validation, modular programming, sorting, and role-based access control. It is intentionally designed as an academic prototype; for real deployment, passwords would need secure hashing and the CSV storage would need to be replaced by a proper database.',10.5,after=0)

footer=sec.footer.paragraphs[0]; footer.alignment=WD_ALIGN_PARAGRAPH.CENTER; footer.paragraph_format.space_before=Pt(4)
r=footer.add_run('New Everest College | BIT First Semester Project Proposal | Samyak Raj Subedi'); set_font(r,8,False,gray)

doc.core_properties.title='College Notice Board Simulation Proposal'
doc.core_properties.author='Samyak Raj Subedi'
doc.save(OUT)
print(OUT)
