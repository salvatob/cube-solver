// https://rubiks-cube-solver.com/2x2/

root = document.querySelector(".editcolor0")?.children
    ?? document.querySelector(".editcolor4")?.children

result = ""
COLORS = "RGWYBO"

function printFaceColors(div) {
//     console.log(div.className)
    for (const c of div.children) {
//         console.log(c.className)
        const color = c.className.charAt(3)
        result += COLORS[parseInt(color)]
    }
}


for (const face of root) {
    printFaceColors(face)
}

console.log(result.substring(0,24))
