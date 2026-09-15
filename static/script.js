/* =========================
   ATM FRONT-END
   ========================= */


/* =========================
   DATA TEMPORAIRE
   ========================= */

let currentUser = null;

let users = [
    {
        id: 0,
        name: "Alice",
        password: "q1w2e3r4t5y61"
    },
    {
        id: 1,
        name: "Michel",
        password: "q1w2e3r4t5y6"
    }
];

let accounts = [
    {
        id: 5,
        userId: 1,
        name: "Michel",
        country: "france",
        phone: "0612345678",
        accountNbr: 6,
        amount: 1000.00,
        accountType: "saving",
        deposit: "2026-09-15"
    }
];


/* =========================
   PAGE MANAGEMENT
   ========================= */

function showPage(pageId)
{
    const pages = document.querySelectorAll(".page");

    pages.forEach(function(page)
    {
        page.classList.remove("active");
    });

    const page = document.getElementById(pageId);

    if (page)
    {
        page.classList.add("active");
    }
}


function showMainMenu()
{
    showPage("mainPage");
}


/* =========================
   MESSAGES
   ========================= */

function showMessage(elementId, message, type)
{
    const element = document.getElementById(elementId);

    if (!element)
    {
        return;
    }

    element.textContent = message;

    element.classList.remove("success");
    element.classList.remove("error");

    if (type)
    {
        element.classList.add(type);
    }
}


/* =========================
   LOGIN
   ========================= */

document
    .getElementById("loginForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const username =
            document.getElementById("loginUsername").value.trim();

        const password =
            document.getElementById("loginPassword").value;

        const user = users.find(function(user)
        {
            return user.name === username &&
                   user.password === password;
        });

        if (!user)
        {
            showMessage(
                "loginMessage",
                "Wrong password or username.",
                "error"
            );

            return;
        }

        currentUser = user;

        document.getElementById("currentUser").textContent =
            currentUser.name;

        document.getElementById("welcomeUser").textContent =
            currentUser.name;

        showPage("mainPage");

        document.getElementById("loginForm").reset();
        showMessage("loginMessage", "", "");
    });


/* =========================
   SHOW REGISTER
   ========================= */

document
    .getElementById("showRegister")
    .addEventListener("click", function()
    {
        showPage("registerPage");
    });


/* =========================
   BACK TO LOGIN
   ========================= */

document
    .getElementById("backToLogin")
    .addEventListener("click", function()
    {
        showPage("loginPage");
    });


/* =========================
   REGISTER
   ========================= */

document
    .getElementById("registerForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const username =
            document.getElementById("registerUsername").value.trim();

        const password =
            document.getElementById("registerPassword").value;

        const confirmation =
            document.getElementById("registerPasswordConfirm").value;

        if (username === "")
        {
            showMessage(
                "registerMessage",
                "Username cannot be empty.",
                "error"
            );

            return;
        }

        if (password !== confirmation)
        {
            showMessage(
                "registerMessage",
                "Passwords do not match.",
                "error"
            );

            return;
        }

        const existingUser = users.find(function(user)
        {
            return user.name === username;
        });

        if (existingUser)
        {
            showMessage(
                "registerMessage",
                "Username already exists.",
                "error"
            );

            return;
        }

        const newUser =
        {
            id: users.length,
            name: username,
            password: password
        };

        users.push(newUser);

        showMessage(
            "registerMessage",
            "User created successfully.",
            "success"
        );

        document.getElementById("registerForm").reset();
    });


/* =========================
   MAIN MENU BUTTONS
   ========================= */

const menuCards =
    document.querySelectorAll(".menu-card[data-page]");

menuCards.forEach(function(card)
{
    card.addEventListener("click", function()
    {
        const pageId = card.dataset.page;

        showPage(pageId);

        if (pageId === "ownedAccountsPage")
        {
            displayOwnedAccounts();
        }
    });
});


/* =========================
   BACK TO MAIN
   ========================= */

const backButtons =
    document.querySelectorAll(".back-main");

backButtons.forEach(function(button)
{
    button.addEventListener("click", function()
    {
        showMainMenu();
    });
});


/* =========================
   LOGOUT
   ========================= */

document
    .getElementById("logoutBtn")
    .addEventListener("click", function()
    {
        currentUser = null;

        showPage("loginPage");
    });


/* =========================
   EXIT
   ========================= */

document
    .getElementById("exitBtn")
    .addEventListener("click", function()
    {
        currentUser = null;

        showPage("loginPage");
    });


/* =========================
   CREATE ACCOUNT
   ========================= */

document
    .getElementById("createAccountForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        if (!currentUser)
        {
            return;
        }

        const accountNbr =
            Number(document.getElementById("createAccountNbr").value);

        const country =
            document.getElementById("createCountry").value.trim();

        const phone =
            document.getElementById("createPhone").value.trim();

        const accountType =
            document.getElementById("createAccountType").value;

        const amount =
            Number(document.getElementById("createAmount").value);

        const date =
            document.getElementById("createDate").value;


        const existingAccount =
            accounts.find(function(account)
            {
                return account.accountNbr === accountNbr;
            });

        if (existingAccount)
        {
            showMessage(
                "createMessage",
                "Account number already exists.",
                "error"
            );

            return;
        }


        const newId =
            accounts.length > 0
                ? accounts[accounts.length - 1].id + 1
                : 0;


        const newAccount =
        {
            id: newId,
            userId: currentUser.id,
            name: currentUser.name,
            country: country,
            phone: phone,
            accountNbr: accountNbr,
            amount: amount,
            accountType: accountType,
            deposit: date
        };


        accounts.push(newAccount);


        showMessage(
            "createMessage",
            "Account created successfully.",
            "success"
        );

        document
            .getElementById("createAccountForm")
            .reset();
    });


/* =========================
   FIND ACCOUNT
   ========================= */

function findAccount(accountNbr)
{
    return accounts.find(function(account)
    {
        return account.accountNbr === Number(accountNbr);
    });
}


/* =========================
   UPDATE ACCOUNT
   ========================= */

document
    .getElementById("updateAccountForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("updateAccountNbr").value);

        const account = findAccount(accountNbr);

        if (!account)
        {
            showMessage(
                "updateMessage",
                "Account not found.",
                "error"
            );

            return;
        }

        if (account.userId !== currentUser.id)
        {
            showMessage(
                "updateMessage",
                "You do not own this account.",
                "error"
            );

            return;
        }


        const country =
            document.getElementById("updateCountry").value.trim();

        const phone =
            document.getElementById("updatePhone").value.trim();

        const accountType =
            document.getElementById("updateAccountType").value;


        if (country !== "")
        {
            account.country = country;
        }

        if (phone !== "")
        {
            account.phone = phone;
        }

        if (accountType !== "")
        {
            account.accountType = accountType;
        }


        showMessage(
            "updateMessage",
            "Account updated successfully.",
            "success"
        );

        document
            .getElementById("updateAccountForm")
            .reset();
    });


/* =========================
   CHECK ACCOUNT
   ========================= */

document
    .getElementById("checkAccountForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("checkAccountNbr").value);

        const account = findAccount(accountNbr);


        if (!account)
        {
            document
                .getElementById("accountDetails")
                .classList.add("hidden");

            showMessage(
                "checkMessage",
                "Account not found.",
                "error"
            );

            return;
        }


        document.getElementById("detailId").textContent =
            account.id;

        document.getElementById("detailNumber").textContent =
            account.accountNbr;

        document.getElementById("detailOwner").textContent =
            account.name;

        document.getElementById("detailCountry").textContent =
            account.country;

        document.getElementById("detailPhone").textContent =
            account.phone;

        document.getElementById("detailAmount").textContent =
            account.amount.toFixed(2) + " $";

        document.getElementById("detailType").textContent =
            account.accountType;

        document.getElementById("detailDeposit").textContent =
            account.deposit;


        document
            .getElementById("accountDetails")
            .classList.remove("hidden");

        showMessage("checkMessage", "", "");
    });


/* =========================
   OWNED ACCOUNTS
   ========================= */

function displayOwnedAccounts()
{
    const list =
        document.getElementById("accountsList");

    list.innerHTML = "";


    if (!currentUser)
    {
        return;
    }


    const ownedAccounts =
        accounts.filter(function(account)
        {
            return account.userId === currentUser.id;
        });


    if (ownedAccounts.length === 0)
    {
        list.innerHTML =
            "<p class='message'>No account found.</p>";

        return;
    }


    ownedAccounts.forEach(function(account)
    {
        const item =
            document.createElement("div");

        item.className = "account-item";


        item.innerHTML = `
            <div>
                <h3>Account #${account.accountNbr}</h3>
                <p>${account.accountType} • ${account.country}</p>
                <p>${account.phone}</p>
            </div>

            <div class="account-balance">
                ${account.amount.toFixed(2)} $
            </div>
        `;


        list.appendChild(item);
    });
}


/* =========================
   TRANSACTION TABS
   ========================= */

const transactionTabs =
    document.querySelectorAll(".transaction-tab");

transactionTabs.forEach(function(tab)
{
    tab.addEventListener("click", function()
    {
        transactionTabs.forEach(function(otherTab)
        {
            otherTab.classList.remove("active");
        });

        tab.classList.add("active");


        const transaction =
            tab.dataset.transaction;


        document
            .getElementById("depositForm")
            .classList.add("hidden");

        document
            .getElementById("withdrawForm")
            .classList.add("hidden");

        document
            .getElementById("transferForm")
            .classList.add("hidden");


        if (transaction === "deposit")
        {
            document
                .getElementById("depositForm")
                .classList.remove("hidden");
        }

        if (transaction === "withdraw")
        {
            document
                .getElementById("withdrawForm")
                .classList.remove("hidden");
        }

        if (transaction === "transfer")
        {
            document
                .getElementById("transferForm")
                .classList.remove("hidden");
        }
    });
});


/* =========================
   DEPOSIT
   ========================= */

document
    .getElementById("depositForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("depositAccount").value);

        const amount =
            Number(document.getElementById("depositAmount").value);

        const account = findAccount(accountNbr);


        if (!account)
        {
            showMessage(
                "transactionMessage",
                "Account not found.",
                "error"
            );

            return;
        }


        if (account.userId !== currentUser.id)
        {
            showMessage(
                "transactionMessage",
                "You do not own this account.",
                "error"
            );

            return;
        }


        if (amount <= 0)
        {
            showMessage(
                "transactionMessage",
                "Invalid amount.",
                "error"
            );

            return;
        }


        account.amount += amount;


        showMessage(
            "transactionMessage",
            "Deposit successful. New balance: " +
            account.amount.toFixed(2) +
            " $",
            "success"
        );

        document.getElementById("depositForm").reset();
    });


/* =========================
   WITHDRAW
   ========================= */

document
    .getElementById("withdrawForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("withdrawAccount").value);

        const amount =
            Number(document.getElementById("withdrawAmount").value);

        const account = findAccount(accountNbr);


        if (!account)
        {
            showMessage(
                "transactionMessage",
                "Account not found.",
                "error"
            );

            return;
        }


        if (account.userId !== currentUser.id)
        {
            showMessage(
                "transactionMessage",
                "You do not own this account.",
                "error"
            );

            return;
        }


        if (amount <= 0)
        {
            showMessage(
                "transactionMessage",
                "Invalid amount.",
                "error"
            );

            return;
        }


        if (amount > account.amount)
        {
            showMessage(
                "transactionMessage",
                "Insufficient balance!",
                "error"
            );

            return;
        }


        account.amount -= amount;


        showMessage(
            "transactionMessage",
            "Withdrawal successful. New balance: " +
            account.amount.toFixed(2) +
            " $",
            "success"
        );

        document.getElementById("withdrawForm").reset();
    });


/* =========================
   TRANSFER
   ========================= */

document
    .getElementById("transferForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const fromNbr =
            Number(document.getElementById("transferFrom").value);

        const toNbr =
            Number(document.getElementById("transferTo").value);

        const amount =
            Number(document.getElementById("transferAmount").value);


        const fromAccount = findAccount(fromNbr);
        const toAccount = findAccount(toNbr);


        if (!fromAccount || !toAccount)
        {
            showMessage(
                "transactionMessage",
                "One or both accounts were not found.",
                "error"
            );

            return;
        }


        if (fromAccount.userId !== currentUser.id)
        {
            showMessage(
                "transactionMessage",
                "You do not own the source account.",
                "error"
            );

            return;
        }


        if (fromNbr === toNbr)
        {
            showMessage(
                "transactionMessage",
                "Cannot transfer to the same account.",
                "error"
            );

            return;
        }


        if (amount <= 0)
        {
            showMessage(
                "transactionMessage",
                "Invalid amount.",
                "error"
            );

            return;
        }


        if (amount > fromAccount.amount)
        {
            showMessage(
                "transactionMessage",
                "Insufficient balance!",
                "error"
            );

            return;
        }


        fromAccount.amount -= amount;
        toAccount.amount += amount;


        showMessage(
            "transactionMessage",
            "Transfer successful.",
            "success"
        );

        document.getElementById("transferForm").reset();
    });


/* =========================
   REMOVE ACCOUNT
   ========================= */

document
    .getElementById("removeAccountForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("removeAccountNbr").value);

        const account = findAccount(accountNbr);


        if (!account)
        {
            showMessage(
                "removeMessage",
                "Account not found.",
                "error"
            );

            return;
        }


        if (account.userId !== currentUser.id)
        {
            showMessage(
                "removeMessage",
                "You do not own this account.",
                "error"
            );

            return;
        }


        const confirmed =
            confirm(
                "Are you sure you want to remove account #" +
                accountNbr +
                "?"
            );


        if (!confirmed)
        {
            return;
        }


        accounts =
            accounts.filter(function(item)
            {
                return item.accountNbr !== accountNbr;
            });


        showMessage(
            "removeMessage",
            "Account removed successfully.",
            "success"
        );

        document
            .getElementById("removeAccountForm")
            .reset();
    });


/* =========================
   TRANSFER OWNERSHIP
   ========================= */

document
    .getElementById("transferOwnershipForm")
    .addEventListener("submit", function(event)
    {
        event.preventDefault();

        const accountNbr =
            Number(document.getElementById("ownershipAccount").value);

        const newOwnerName =
            document.getElementById("newOwner").value.trim();


        const account = findAccount(accountNbr);

        const newOwner =
            users.find(function(user)
            {
                return user.name === newOwnerName;
            });


        if (!account)
        {
            showMessage(
                "ownershipMessage",
                "Account not found.",
                "error"
            );

            return;
        }


        if (account.userId !== currentUser.id)
        {
            showMessage(
                "ownershipMessage",
                "You do not own this account.",
                "error"
            );

            return;
        }


        if (!newOwner)
        {
            showMessage(
                "ownershipMessage",
                "New owner not found.",
                "error"
            );

            return;
        }


        account.userId = newOwner.id;
        account.name = newOwner.name;


        showMessage(
            "ownershipMessage",
            "Ownership transferred successfully.",
            "success"
        );

        document
            .getElementById("transferOwnershipForm")
            .reset();
    });