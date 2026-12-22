import IngredientComponent from "./ingredientcomponent"
import React, { useState } from "react"
function Inputbar(event){

    const [count,setCount] = useState(0);
    const [ingredients,setingredients] = useState([])
    function addIngredient(event){
        event.preventDefault()
        const formData = new FormData(event.currentTarget)
        const newIngredient = formData.get("ingredient")
        setingredients(function(prevIngredients){
            return [...prevIngredients,newIngredient]
        })
        setCount(function(prevCount){
            return prevCount+1
        })
    }

    return(
        <form action="" onSubmit={addIngredient}>
            <input type="text" placeholder="ingredient" name="ingredient"/>
            <button >Add Ingredient</button>
            <p>Number of ingredients {count}</p>
            <ul>
                {ingredients.map(function(element,index){
                    return <li key={index} class="ingredientElement">  {element} </li>
                })}
            </ul>
        </form>
    )
}

export default Inputbar