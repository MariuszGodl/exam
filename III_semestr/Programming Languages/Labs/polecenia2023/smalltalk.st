Object subclass: #Polygon
	instanceVariableNames: 'vertices name '
	classVariableNames: ''
	poolDictionaries: ''
	category: 'ProgrammingLanguages'!

!Polygon methodsFor: 'initialize-release'!

initialize: numberOfVertices name: newName
	"object constructor"

	name:=newName.
	vertices:=Array new: numberOfVertices.
	vertices at: 1 put: 0@0.! !

!Polygon methodsFor: 'accessing'!

name
	"gets polygon name"

	^name!

name: new_name
	"sets new name of the polygon"

	name:=new_name! !



Polygon subclass: #Square
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'ProgrammingLanguages'!


!Square methodsFor: 'arithmetic'!

+ figure
	"add 2 figures by adding their areas"

	| a |

	a:=self area + figure area.
	^(Square new) initialize: a sqrt! !

!Square methodsFor: 'actions'!

area
	"compute area of the square"

	^(vertices at: 2) x squared! !

!Square methodsFor: 'initialize-release'!

initialize: side
	"create a square of the given side length"

	super initialize: 4 name: 'Square'.
	vertices at: 2 put: side@0.
	vertices at: 3 put: side@side.
	vertices at: 4 put: 0@side.! !
