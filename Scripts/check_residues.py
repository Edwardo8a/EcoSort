with open(r'D:\01_Proyectos\UnrealProjects\EcoSort\Scripts\ecosort_unreal_nivel1.py', 'r', encoding='utf-8') as f:
    text = f.read()

idx = text.find('Residuos')
while idx != -1:
    print(text[max(0, idx-50):min(len(text), idx+300)])
    print("="*40)
    idx = text.find('Residuos', idx+1)
