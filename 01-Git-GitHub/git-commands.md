# Git & GitHub – Command Reference

## 1. GitHub Basics

### Check Git version
```bash
git --version
```

### Configure username and email
```bash
git config --global user.name "Your Name"
git config --global user.email "your-email@example.com"
```

### Initialize or clone a repository
```bash
git init
git clone <repository-url>
```

### Check repository status
```bash
git status
```

### List branches
```bash
git branch
```

### Create a branch
```bash
git branch <branch-name>
```

### Switch to an existing branch
```bash
git switch <branch-name>
```

### Create and switch to a new branch
```bash
git switch -c <branch-name>
```

---

## 2. Git Pull, Push & Commit

### Check changed files
```bash
git status
```

### Stage a specific file
```bash
git add <filename>
```

### Stage all changes
```bash
git add .
```

### Commit staged changes
```bash
git commit -m "Commit message"
```

### Push commits to the remote repository
```bash
git push
```

### Push and set upstream tracking
```bash
git push -u origin main
```

### Pull the latest changes into the current branch
```bash
git pull origin main
```

### Fetch remote updates without merging
```bash
git fetch origin
```

### View configured remote repositories
```bash
git remote -v
```

### Change the remote repository URL
```bash
git remote set-url origin <repository-url>
```

### View commit history
```bash
git log --oneline
```

---

## 3. Pull Requests & Releases

### A. Pull Request workflow

**1. Create and switch to a feature branch**
```bash
git switch -c feature/<feature-name>
```

**2. Stage and commit your changes**
```bash
git add .
git commit -m "Add <feature-name>"
```

**3. Push the feature branch**
```bash
git push -u origin feature/<feature-name>
```

**4. Create the Pull Request on GitHub**

1. Open your GitHub repository.
2. Go to **Pull Requests**.
3. Select **New Pull Request**.
4. Set `main` as the base branch.
5. Select your feature branch as the compare branch.
6. Add a title and description.
7. Select **Create Pull Request**.
8. Review the changes and merge the Pull Request when ready.

**5. Update your local main branch**
```bash
git switch main
git pull origin main
```

### B. GitHub Release workflow

**1. Create an annotated Git tag**
```bash
git tag -a v1.0.0 -m "First release"
```

**2. Push the tag to GitHub**
```bash
git push origin v1.0.0
```

**3. Publish a GitHub Release**

1. Open your GitHub repository.
2. Go to **Releases**.
3. Select **Draft a new release**.
4. Choose the tag `v1.0.0`.
5. Enter a release title.
6. Add release notes describing the changes.
7. Select **Publish release**.

### View existing tags
```bash
git tag
```

### View details of a tag
```bash
git show v1.0.0
```

---

**Note:** Replace placeholders such as `<repository-url>`, `<branch-name>`, `<filename>` and `<feature-name>` with your actual values. A Git tag identifies a specific commit; a GitHub Release adds release notes and other release information to that tag.
