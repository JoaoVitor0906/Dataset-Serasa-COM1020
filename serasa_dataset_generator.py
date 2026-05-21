#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import random
import csv
from datetime import datetime, timedelta

# 巴西常见姓名
first_names = [
    "João", "Maria", "José", "Ana", "Carlos", "Paulo", "Francisco", "Antônio",
    "Marcos", "Pedro", "Lucas", "Felipe", "André", "Rafael", "Gustavo", "Bruno",
    "Isabella", "Juliana", "Fernanda", "Gabriela", "Beatriz", "Camila", "Patricia",
    "Mariana", "Larissa", "Amanda", "Carolina", "Vanessa", "Thais", "Monica",
    "Roberto", "David", "Michael", "Daniel", "Sergio", "Andre", "Jorge", "Cesar",
    "Alessandra", "Cristina", "Debora", "Elaine", "Fabiana", "Gisele", "Heloisa"
]

last_names = [
    "Silva", "Santos", "Oliveira", "Souza", "Costa", "Ferreira", "Rodrigues",
    "Martins", "Gomes", "Alves", "Rocha", "Carvalho", "Ribeiro", "Pereira",
    "Teixeira", "Barbosa", "Monteiro", "Machado", "Dias", "Gonçalves", "Medeiros",
    "Tavares", "Moreira", "Neves", "Cavalcante", "Aguiar", "Pinto", "Mendes",
    "Lopes", "Campos", "Araújo", "Vieira", "Borges", "Nascimento", "Ramos",
    "Peixoto", "Guerreiro", "Leite", "Maia", "Nunes", "Vargas", "Quintas"
]

domains = ["gmail.com", "outlook.com", "yahoo.com.br", "hotmail.com", "email.com"]

# 生成有效的巴西CPF号码
def generate_cpf():
    """生成有效的巴西CPF号码（包含校验位）"""
    # 生成前9位
    cpf = [random.randint(0, 9) for _ in range(9)]
    
    # 计算第一个校验位
    sum_val = sum(d * (10 - i) for i, d in enumerate(cpf))
    remainder = sum_val % 11
    digit1 = 0 if remainder < 2 else 11 - remainder
    cpf.append(digit1)
    
    # 计算第二个校验位
    sum_val = sum(d * (11 - i) for i, d in enumerate(cpf))
    remainder = sum_val % 11
    digit2 = 0 if remainder < 2 else 11 - remainder
    cpf.append(digit2)
    
    return ''.join(str(d) for d in cpf)

# 生成电话号码
def generate_phone():
    """生成巴西电话号码格式"""
    area_code = random.randint(11, 99)
    number = random.randint(90000000, 99999999)
    return f"({area_code}) 9{number}"

# 生成邮箱
def generate_email(first_name):
    """生成邮箱地址"""
    domain = random.choice(domains)
    number = random.randint(0, 999)
    return f"{first_name.lower()}{number}@{domain}"

# 生成出生日期
def generate_birth_date():
    """生成出生日期 (1950-2005)"""
    start_date = datetime(1950, 1, 1)
    end_date = datetime(2005, 12, 31)
    random_date = start_date + timedelta(days=random.randint(0, (end_date - start_date).days))
    return random_date.strftime("%d/%m/%Y")

# 生成信用评分
def generate_credit_score():
    """生成信用评分 (300-900)"""
    return random.randint(300, 900)

# 生成年收入
def generate_income():
    """生成年收入"""
    return random.randint(15000, 500000)

# 生成待支付账户数
def generate_pending_accounts():
    """生成待支付账户数"""
    return random.randint(0, 5)

# 生成拖欠天数
def generate_days_overdue():
    """生成拖欠天数"""
    return random.randint(0, 1000)

# 生成债务金额
def generate_debt_amount():
    """生成债务金额"""
    return round(random.uniform(0, 100000), 2)

# 生成账户状态
def generate_status():
    """生成账户状态"""
    return random.choice(["Ativo", "Inativo", "Bloqueado"])

def main():
    RECORDS = 50000
    output_file = "serasa_dataset.csv"
    
    print(f"正在生成 {RECORDS} 条数据记录...")
    print("这可能需要几十秒钟...\n")
    
    # 打开CSV文件写入
    with open(output_file, 'w', newline='', encoding='utf-8') as csvfile:
        fieldnames = [
            'ID', 'Nome', 'CPF', 'Email', 'Telefone', 'DataNascimento',
            'Renda', 'ScoreCrediticio', 'ContasPendentes', 'DiasAtraso',
            'MontantaDivida', 'Status'
        ]
        writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
        
        # 写入表头
        writer.writeheader()
        
        # 生成数据行
        for i in range(1, RECORDS + 1):
            first_name = random.choice(first_names)
            last_name = random.choice(last_names)
            full_name = f"{first_name} {last_name}"
            
            row = {
                'ID': i,
                'Nome': full_name,
                'CPF': generate_cpf(),
                'Email': generate_email(first_name),
                'Telefone': generate_phone(),
                'DataNascimento': generate_birth_date(),
                'Renda': generate_income(),
                'ScoreCrediticio': generate_credit_score(),
                'ContasPendentes': generate_pending_accounts(),
                'DiasAtraso': generate_days_overdue(),
                'MontantaDivida': generate_debt_amount(),
                'Status': generate_status()
            }
            
            writer.writerow(row)
            
            # 每10000条显示进度
            if i % 10000 == 0:
                print(f"✓ 已生成 {i:,} 条记录")
    
    print(f"\n{'='*50}")
    print(f"✓ 数据集生成完成！")
    print(f"{'='*50}")
    print(f"文件已保存为: {output_file}")
    print(f"总记录数: {RECORDS:,}")
    print(f"文件位置: {output_file}")
    print(f"\n数据集包含的字段:")
    print("  - ID (编号)")
    print("  - Nome (姓名)")
    print("  - CPF (巴西身份证)")
    print("  - Email (邮箱)")
    print("  - Telefone (电话)")
    print("  - DataNascimento (出生日期)")
    print("  - Renda (年收入)")
    print("  - ScoreCrediticio (信用评分)")
    print("  - ContasPendentes (待支付账户数)")
    print("  - DiasAtraso (拖欠天数)")
    print("  - MontantaDivida (债务金额)")
    print("  - Status (账户状态)")

if __name__ == "__main__":
    main()
