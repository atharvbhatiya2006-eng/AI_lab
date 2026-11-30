import numpy as np
import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from sklearn.tree import DecisionTreeClassifier
from sklearn.semi_supervised import LabelPropagation
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, classification_report

# Load dataset
data = pd.read_csv("Telco-Customer-Churn.csv")

# Data preprocessing
data.drop("customerID", axis=1, inplace=True)

data["TotalCharges"] = pd.to_numeric(
    data["TotalCharges"], errors="coerce")

data["TotalCharges"] = data["TotalCharges"].fillna(
    data["TotalCharges"].median())

# Separate features and target
X = data.drop("Churn", axis=1)
y = data["Churn"].map({"Yes": 1, "No": 0})

# Encode categorical features
X = pd.get_dummies(X, drop_first=True)

# Split dataset
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42, stratify=y)

# Feature scaling
scaler = StandardScaler()
X_train = scaler.fit_transform(X_train)
X_test = scaler.transform(X_test)

# Hide labels for semi-supervised learning
y_semi = y_train.to_numpy().copy()
rng = np.random.default_rng(42)

indices = rng.choice(len(y_semi),
                     size=len(y_semi)//2, replace=False)

y_semi[indices] = -1

# Define models
models = {
    "Supervised - Decision Tree": DecisionTreeClassifier(random_state=42),
    "Semi-Supervised - Label Propagation": LabelPropagation(),
    "Ensemble - Random Forest": RandomForestClassifier(random_state=42)
}

results = {}

# Train and evaluate models
for name, model in models.items():

    if "Semi-Supervised" in name:
        model.fit(X_train, y_semi)
    else:
        model.fit(X_train, y_train)

    y_pred = model.predict(X_test)
    accuracy = accuracy_score(y_test, y_pred)
    results[name] = accuracy

    print("\n", name)
    print("Accuracy:", round(accuracy * 100, 2), "%")
    print(classification_report(y_test, y_pred, zero_division=0))

# Compare performance
print("\n===== MODEL COMPARISON =====")

for name, accuracy in results.items():
    print(name, ":", round(accuracy * 100, 2), "%")

print("\nBest Model:", max(results, key=results.get))