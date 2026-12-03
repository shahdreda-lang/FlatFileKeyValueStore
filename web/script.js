
const keyInput = document.getElementById("key");
const valueInput = document.getElementById("value");
const result = document.getElementById("result");

// Display success or error messages
function showMessage(message) {
    result.innerHTML = "";

    const isError = /error|failed|not found|invalid/i.test(message);

    result.className = isError ? "result-error" : "result-success";
    result.textContent = message;
}

// Display records in a table
function showTable(data) {
    result.innerHTML = "";
    result.className = "result-table";

    const lines = data.split("\n").filter(line => line.trim() !== "");

    const records = lines.map(line => {
        const match = line.match(/Key:\s*(.*?)\s*\|\s*Value:\s*(.*)/);

        if (!match) return null;

        return {
            key: match[1],
            value: match[2]
        };
    }).filter(record => record !== null);

    if (records.length === 0) {
        showMessage(data.trim() || "No records found.");
        return;
    }

    const table = document.createElement("table");

    const header = document.createElement("tr");

    ["Key", "Value"].forEach(text => {
        const th = document.createElement("th");
        th.textContent = text;
        header.appendChild(th);
    });

    const thead = document.createElement("thead");
    thead.appendChild(header);
    table.appendChild(thead);

    const tbody = document.createElement("tbody");

    records.forEach(record => {
        const row = document.createElement("tr");

        const keyCell = document.createElement("td");
        keyCell.textContent = record.key;

        const valueCell = document.createElement("td");
        valueCell.textContent = record.value;

        row.appendChild(keyCell);
        row.appendChild(valueCell);
        tbody.appendChild(row);
    });

    table.appendChild(tbody);
    result.appendChild(table);
}

// SET
document.getElementById("setBtn").addEventListener("click", async function() {
    const key = keyInput.value;
    const value = valueInput.value;

    try {
        const response = await fetch("http://localhost:8080/set", {
            method: "POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: `key=${encodeURIComponent(key)}&value=${encodeURIComponent(value)}`
        });

        showMessage(await response.text());
    } catch (error) {
        showMessage("Server connection failed!");
    }
});

// GET
document.getElementById("getBtn").addEventListener("click", async function() {
    const key = keyInput.value;

    try {
        const response = await fetch(
            `http://localhost:8080/get?key=${encodeURIComponent(key)}`
        );

        showMessage(await response.text());
    } catch (error) {
        showMessage("Server connection failed!");
    }
});

// DELETE
document.getElementById("deleteBtn").addEventListener("click", async function() {
    const key = keyInput.value;

    try {
        const response = await fetch("http://localhost:8080/delete", {
            method: "POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: `key=${encodeURIComponent(key)}`
        });

        showMessage(await response.text());
    } catch (error) {
        showMessage("Server connection failed!");
    }
});

// LIST
document.getElementById("listBtn").addEventListener("click", async function() {
    try {
        const response = await fetch("http://localhost:8080/list");
        const data = await response.text();

        showTable(data);
    } catch (error) {
        showMessage("Server connection failed!");
    }
});
