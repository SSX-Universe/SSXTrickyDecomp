import sys,json; sys.path.insert(0,'tools')
import matching_report as m
units=json.load(open('objdiff.json'))['units']
r=m.collect(units); json.dump(r,open('.scratch/collect.json','w'),default=str); print(type(r),str(r)[:600])
