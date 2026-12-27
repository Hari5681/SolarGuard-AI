"""Measured-only example. Does not create synthetic training data."""
import argparse,csv,json,math
from pathlib import Path
import numpy as np
from sklearn.model_selection import GroupShuffleSplit
from sklearn.tree import DecisionTreeClassifier,export_text
from sklearn.dummy import DummyClassifier
from sklearn.metrics import classification_report,confusion_matrix
p=argparse.ArgumentParser()
p.add_argument("csv",type=Path);p.add_argument("--out",type=Path,required=True)
a=p.parse_args()
features=["voltage_v","current_a","panel_temp_c","light_rel","expected_power_w"]
records=[]
with a.csv.open(newline="",encoding="utf-8-sig") as f:
    for r in csv.DictReader(f):
        if r["source"]!="measured" or r["sensor_valid"].lower() not in {"1","true"} or r["load_expected_connected"].lower() not in {"1","true"}:
            continue
        if not all(r.get(k) for k in ["run_id","label","load_id","calibration_id"]):continue
        try:x=[float(r[k]) for k in features]
        except (ValueError,KeyError):continue
        if not all(math.isfinite(v) for v in x) or min(x[:2])<0 or not 0<=x[3]<=1 or x[4]<=0:continue
        records.append((x,r["label"],r["run_id"],r["load_id"],r["calibration_id"]))
if len(records)<10 or len({r[1] for r in records})<2 or len({r[2] for r in records})<4:
    raise SystemExit("Collect real labeled data: need >=10 valid records, >=2 classes, >=4 independent runs; more strongly recommended.")
if len({(r[3],r[4]) for r in records})!=1:raise SystemExit("Starter expects one consistent load/calibration.")
x=np.array([r[0]+[r[0][0]*r[0][1],(r[0][4]-r[0][0]*r[0][1])/r[0][4]] for r in records])
y=np.array([r[1] for r in records]);g=np.array([r[2] for r in records])
train,test=next(GroupShuffleSplit(n_splits=1,test_size=.3,random_state=42).split(x,y,g))
if set(y[train])!=set(y) or set(y[test])!=set(y):raise SystemExit("Fixed grouped split lacks a class. Collect more independent runs; avoid cherry-picking seeds.")
assert not set(g[train])&set(g[test])
labels=sorted(set(y)); results={"features":features+["actual_power_w","relative_loss"],"train_runs":sorted(set(g[train])),"test_runs":sorted(set(g[test])),"labels":labels,"caution":"Row-level metrics only; not event metrics or device validation."}
tree=DecisionTreeClassifier(max_depth=4,min_samples_leaf=5,class_weight="balanced",random_state=42)
for name,model in [("majority_baseline",DummyClassifier(strategy="most_frequent")),("tree",tree)]:
    model.fit(x[train],y[train]);pred=model.predict(x[test])
    results[name]={"report":classification_report(y[test],pred,labels=labels,output_dict=True,zero_division=0),"confusion_matrix":confusion_matrix(y[test],pred,labels=labels).tolist()}
a.out.mkdir(parents=True,exist_ok=False)
(a.out/"metrics.json").write_text(json.dumps(results,indent=2),encoding="utf-8")
(a.out/"tree.txt").write_text(export_text(tree,feature_names=results["features"]),encoding="utf-8")
print("Saved held-out row metrics; validate event-level performance and device parity separately.")
