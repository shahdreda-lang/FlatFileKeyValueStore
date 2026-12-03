
const keyInput = document.getElementById("key");
const valueInput = document.getElementById("value");
const result = document.getElementById("result");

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

        result.textContent = await response.text();
    } catch (error) {
        result.textContent = "Server connection failed!";
    }
});

// GET
document.getElementById("getBtn").addEventListener("click", async function() {
    const key = keyInput.value;

    try {
        const response = await fetch(
            `http://localhost:8080/get?key=${encodeURIComponent(key)}`
        );

        result.textContent = await response.text();
    } catch (error) {
        result.textContent = "Server connection failed!";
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

        result.textContent = await response.text();
    } catch (error) {
        result.textContent = "Server connection failed!";
    }
});

// LIST
document.getElementById("listBtn").addEventListener("click", async function() {
    try {
        const response = await fetch("http://localhost:8080/list");

        result.textContent = await response.text();
    } catch (error) {
        result.textContent = "Server connection failed!";
    }
});
