// https://rubiks-cube-solver.com/2x2/
// https://rubiks-cube-solver.com/3x3/


root =  document.querySelector(".editcolor0") ??
    document.querySelector(".editcolor4") ??
    document.querySelector("#wrapCube")

is3x3 = root.id === "wrapCube"

root=root.children
result = ""
function printFaceColors(div) {
    if (is3x3) {
        COLORS = "WOGRBY"
        skip = 0
        for (const c of div.children) {
            if (skip++ < 2) continue
            const color = c.className.charAt(5)
            result += COLORS[parseInt(color) - 1]
        }
    } else {
        COLORS = "RGWYBO"
        for (const c of div.children) {
            const color = c.className.charAt(3)
            result += COLORS[parseInt(color)]
        }
    }
}

for (const face of root) printFaceColors(face)
r=is3x3 ? result : result.substring(0, 24)
console.log(r)


